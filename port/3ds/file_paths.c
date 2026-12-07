/* file area: maps the 1998 game's path spellings to the Steam Edition tree on the SD card, and keeps
 * the game's (virtual) current directory.
 *
 * Layout on the card:
 *   sdmc:/3ds/ff7-3ds/            app root (plat_root_dir)
 *   sdmc:/3ds/ff7-3ds/data/       the Steam Edition ff7/workingdir/data tree
 *   sdmc:/3ds/ff7-3ds/save/       save files (created on demand)
 *
 * The game builds paths from registry values (AppPath "/ff7/", DataPath "/ff7/data/", MoviePath,
 * the CD drive "D:\" + "ff7/") and from relative names after a chdir. Everything funnels into
 * plat_map_path. The SD card of the emulator is case sensitive, so every existing component is
 * matched case-insensitively against a cached directory listing and rewritten to its on-disk case. */
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

#include <3ds/synchronization.h>

#include "platform.h"
#include "win32/file.h"

#define PM_MAX 512
#define MAX_COMPS 64
#define LIST_CACHE 12

static LightLock g_lock = 1; /* LightLock_Init() stores 1 */

/* ---- roots --------------------------------------------------------------------------------- */

static char g_app[96];   /* "sdmc:/3ds/ff7-3ds" (no trailing slash) */
static char g_data[112]; /* g_app + "/data" */
static int g_app_len, g_data_len;
static char g_cwd[PM_MAX]; /* virtual current directory, an absolute sdmc: path; "" = data root */

static void init_roots(void)
{
    if (g_app_len)
        return;
    const char *r = plat_root_dir();
    if (!r || !*r)
        r = "sdmc:/3ds/ff7-3ds/";
    snprintf(g_app, sizeof g_app, "%s", r);
    int n = (int)strlen(g_app);
    while (n > 0 && g_app[n - 1] == '/')
        g_app[--n] = 0;
    snprintf(g_data, sizeof g_data, "%s/data", g_app);
    g_app_len = (int)strlen(g_app);
    g_data_len = (int)strlen(g_data);
}

/* ---- directory listing cache (for case-correct lookup) -------------------------------------- */

typedef struct {
    char *dir; /* exact path the listing was read from */
    char **names;
    int count;
} ListEntry;

static ListEntry g_lists[LIST_CACHE];
static int g_list_next;

static void list_free(ListEntry *e)
{
    for (int i = 0; i < e->count; i++)
        free(e->names[i]);
    free(e->names);
    free(e->dir);
    e->names = NULL;
    e->dir = NULL;
    e->count = 0;
}

static int list_read(ListEntry *e, const char *dir)
{
    DIR *d = opendir(dir);
    if (!d)
        return 0;
    int cap = 32;
    char **v = (char **)malloc(cap * sizeof *v);
    int n = 0;
    struct dirent *de;
    while (v && (de = readdir(d)) != NULL) {
        if (n == cap) {
            char **nv = (char **)realloc(v, cap * 2 * sizeof *v);
            if (!nv)
                break;
            v = nv;
            cap *= 2;
        }
        char *s = strdup(de->d_name);
        if (!s)
            break;
        v[n++] = s;
    }
    closedir(d);
    e->names = v;
    e->count = n;
    e->dir = strdup(dir);
    return 1;
}

/* Look `name` up in the listing of `dir`; on success copy the on-disk spelling to `actual`.
 * A miss on a cached listing rereads the directory once, since the game creates files itself. */
static int list_lookup(const char *dir, const char *name, char *actual, int actual_cap)
{
    for (int pass = 0; pass < 2; pass++) {
        ListEntry *e = NULL;
        for (int i = 0; i < LIST_CACHE; i++)
            if (g_lists[i].dir && strcmp(g_lists[i].dir, dir) == 0) {
                e = &g_lists[i];
                break;
            }
        int fresh = 0;
        if (!e || pass == 1) {
            if (e) {
                list_free(e);
            } else {
                e = &g_lists[g_list_next];
                g_list_next = (g_list_next + 1) % LIST_CACHE;
                if (e->dir)
                    list_free(e);
            }
            if (!list_read(e, dir))
                return 0;
            fresh = 1;
        }
        int hit = -1;
        for (int i = 0; i < e->count; i++) {
            if (strcmp(e->names[i], name) == 0) {
                hit = i;
                break;
            }
            if (hit < 0 && strcasecmp(e->names[i], name) == 0)
                hit = i;
        }
        if (hit >= 0) {
            snprintf(actual, actual_cap, "%s", e->names[hit]);
            return 1;
        }
        if (fresh)
            return 0;
    }
    return 0;
}

/* Rewrite the components of `path` after the first `skip` bytes to their on-disk case, in place.
 * Returns 1 when the path exists afterwards. Unmatched trailing components stay as given. */
static int resolve_case(char *path, int skip)
{
    struct stat st;
    if (stat(path, &st) == 0)
        return 1;
    int len = (int)strlen(path);
    if (skip > len || (path[skip] != '/' && path[skip] != 0))
        return 0;
    int pos = skip;
    while (path[pos] == '/') {
        int cs = pos + 1;
        int ce = cs;
        while (path[ce] && path[ce] != '/')
            ce++;
        if (ce == cs)
            break;
        char dir[PM_MAX], name[300], actual[300];
        if (cs - 1 >= (int)sizeof dir || ce - cs >= (int)sizeof name)
            return 0;
        memcpy(dir, path, pos);
        dir[pos] = 0;
        memcpy(name, path + cs, ce - cs);
        name[ce - cs] = 0;
        if (!list_lookup(dir, name, actual, sizeof actual))
            return 0;
        if ((int)strlen(actual) == ce - cs)
            memcpy(path + cs, actual, ce - cs);
        pos = ce;
    }
    return stat(path, &st) == 0;
}

/* ---- path parsing ---------------------------------------------------------------------------- */

typedef struct {
    char *c[MAX_COMPS];
    int n;
} Comps;

/* Split `s` (slashes only, edited in place) into components, resolving "." and "..". */
static void push_comps(Comps *cs, char *s)
{
    while (*s) {
        while (*s == '/')
            s++;
        if (!*s)
            break;
        char *st = s;
        while (*s && *s != '/')
            s++;
        if (*s)
            *s++ = 0;
        if (strcmp(st, ".") == 0)
            continue;
        if (strcmp(st, "..") == 0) {
            if (cs->n > 0)
                cs->n--;
            continue;
        }
        if (cs->n < MAX_COMPS)
            cs->c[cs->n++] = st;
    }
}

/* Directories of the Steam tree that start a data-relative path. */
static const char *const k_data_dirs[] = {
    "battle", "cd", "field", "kernel", "lang-de", "lang-en", "lang-es", "lang-fr", "lang-ja",
    "layout_pc", "menu", "midi", "minigame", "movies", "music", "music_ogg", "png", "sound", "wm",
    NULL};

static int is_data_dir(const char *c)
{
    for (int i = 0; k_data_dirs[i]; i++)
        if (strcasecmp(c, k_data_dirs[i]) == 0)
            return 1;
    return 0;
}

static void join(char *out, int cap, const char *base, const Comps *cs, int from)
{
    int n = snprintf(out, cap, "%s", base);
    for (int i = from; i < cs->n && n < cap - 1; i++)
        n += snprintf(out + n, cap - n, "/%s", cs->c[i]);
    if (cs->n <= from && strcmp(base, "sdmc:") == 0)
        snprintf(out, cap, "sdmc:/");
}

static int starts_with_ci(const char *s, const char *prefix, int plen)
{
    return strncasecmp(s, prefix, plen) == 0 && (s[plen] == '/' || s[plen] == 0);
}

/* Data-relative remaps of the Steam layout, tried in order; the first candidate that exists wins,
 * else the first candidate is returned (so creating files works). */
static void remap_data(char *path, int cap)
{
    const char *r = path + g_data_len;
    char c0[64] = "";
    const char *rest = ""; /* begins with '/' or is empty */
    if (*r == '/') {
        const char *e = r + 1;
        while (*e && *e != '/')
            e++;
        int l = (int)(e - (r + 1));
        if (l < (int)sizeof c0) {
            memcpy(c0, r + 1, l);
            c0[l] = 0;
        }
        rest = e;
    }
    char cand[2][PM_MAX];
    int n = 0;
    if (strcasecmp(c0, "kernel") == 0) {
        snprintf(cand[n++], PM_MAX, "%s/lang-en/kernel%s", g_data, rest);
    } else if (strcasecmp(c0, "battle") == 0) {
        snprintf(cand[n++], PM_MAX, "%s/battle%s", g_data, rest);
        snprintf(cand[n++], PM_MAX, "%s/lang-en/battle%s", g_data, rest);
    } else if (strcasecmp(c0, "movies") == 0) {
        snprintf(cand[n++], PM_MAX, "%s/movies%s", g_data, rest);
        snprintf(cand[n++], PM_MAX, "%s/lang-en/movies%s", g_data, rest);
    } else if (strcasecmp(c0, "music") == 0) {
        snprintf(cand[n++], PM_MAX, "%s/music%s", g_data, rest);
        snprintf(cand[n++], PM_MAX, "%s/music_ogg%s", g_data, rest);
    } else {
        snprintf(cand[n++], PM_MAX, "%s", path);
    }
    for (int i = 0; i < n; i++)
        if (resolve_case(cand[i], g_data_len)) {
            snprintf(path, cap, "%s", cand[i]);
            return;
        }
    snprintf(path, cap, "%s", cand[0]);
}

static void finalize(char *path, int cap)
{
    if (starts_with_ci(path, g_data, g_data_len)) {
        memcpy(path, g_data, g_data_len); /* canonical case of the root */
        remap_data(path, cap);
    } else if (starts_with_ci(path, g_app, g_app_len)) {
        memcpy(path, g_app, g_app_len);
        resolve_case(path, g_app_len);
    } else {
        resolve_case(path, 5); /* after "sdmc:" */
    }
}

static const char *cwd_or_data(void)
{
    return g_cwd[0] ? g_cwd : g_data;
}

static void map_locked(const char *game_path, char *out, int cap)
{
    init_roots();
    char buf[PM_MAX], vb[PM_MAX], P[PM_MAX];
    Comps cs = {{0}, 0};
    snprintf(buf, sizeof buf, "%s", game_path ? game_path : "");
    for (char *q = buf; *q; q++)
        if (*q == '\\')
            *q = '/';
    const char *p = buf;
    int mode; /* 0 absolute sdmc:, 1 rooted game path (drive or leading slash), 2 relative */
    if (strncasecmp(p, "sdmc:", 5) == 0) {
        p += 5;
        mode = 0;
    } else {
        int rooted = 0;
        if (isalpha((unsigned char)p[0]) && p[1] == ':') {
            p += 2;
            rooted = 1;
        }
        if (*p == '/')
            rooted = 1;
        mode = rooted ? 1 : 2;
    }

    if (mode == 2) {
        const char *cwd = cwd_or_data();
        int at_root = (starts_with_ci(cwd, g_data, g_data_len) && cwd[g_data_len] == 0) ||
                      (starts_with_ci(cwd, g_app, g_app_len) && cwd[g_app_len] == 0);
        const char *t = p;
        while (t[0] == '.' && t[1] == '/')
            t += 2;
        char first[16];
        int fl = 0;
        while (t[fl] && t[fl] != '/' && fl < 15)
            fl++;
        memcpy(first, t, fl);
        first[fl] = 0;
        if (at_root && (strcasecmp(first, "data") == 0 || strcasecmp(first, "save") == 0)) {
            mode = 1; /* "data\field\x" relative to the install: scan like a rooted path */
        } else {
            snprintf(vb, sizeof vb, "%s", cwd + 5);
            push_comps(&cs, vb);
            push_comps(&cs, (char *)p);
            join(P, sizeof P, "sdmc:", &cs, 0);
        }
    } else if (mode == 0) {
        push_comps(&cs, (char *)p);
        join(P, sizeof P, "sdmc:", &cs, 0);
    }
    if (mode == 1) {
        push_comps(&cs, (char *)p);
        int ff7 = -1, i;
        for (i = 0; i < cs.n; i++) {
            const char *c = cs.c[i];
            if (strcasecmp(c, "data") == 0) {
                join(P, sizeof P, g_data, &cs, i + 1);
                break;
            }
            if (is_data_dir(c)) {
                join(P, sizeof P, g_data, &cs, i);
                break;
            }
            if (strcasecmp(c, "save") == 0) {
                join(P, sizeof P, g_app, &cs, i);
                break;
            }
            if (ff7 < 0 && strcasecmp(c, "ff7") == 0)
                ff7 = i;
        }
        if (i == cs.n) /* no marker: relative to the app root, after an "ff7" component if any */
            join(P, sizeof P, g_app, &cs, ff7 >= 0 ? ff7 + 1 : 0);
    }
    finalize(P, sizeof P);
    snprintf(out, cap, "%s", P);
}

/* ---- public ---------------------------------------------------------------------------------- */

char *plat_map_path(const char *game_path, char *out, unsigned cap)
{
    if (!out || cap == 0)
        return out;
    LightLock_Lock(&g_lock);
    map_locked(game_path, out, (int)cap);
    LightLock_Unlock(&g_lock);
    return out;
}

char *plat_file_getcwd(char *buf, int cap)
{
    if (!buf || cap <= 0)
        return NULL;
    LightLock_Lock(&g_lock);
    init_roots();
    const char *c = cwd_or_data();
    int ok = (int)strlen(c) < cap;
    if (ok)
        strcpy(buf, c);
    LightLock_Unlock(&g_lock);
    return ok ? buf : NULL;
}

int plat_file_chdir(const char *dir)
{
    char m[PM_MAX];
    struct stat st;
    int rc = -1;
    LightLock_Lock(&g_lock);
    map_locked(dir, m, sizeof m);
    if (stat(m, &st) == 0 && S_ISDIR(st.st_mode)) {
        snprintf(g_cwd, sizeof g_cwd, "%s", m);
        rc = 0;
    }
    LightLock_Unlock(&g_lock);
    return rc;
}

/* mkdir every missing directory of `path`; the last component too when `last` is set. */
static void mk_all(const char *path, int last)
{
    char t[PM_MAX];
    snprintf(t, sizeof t, "%s", path);
    int len = (int)strlen(t);
    int start = g_app_len + 1; /* never touch sdmc:/3ds itself */
    if (len <= start || strncasecmp(t, g_app, g_app_len) != 0)
        start = 6; /* after "sdmc:/" */
    for (int i = start; i <= len; i++) {
        if (t[i] == '/' || (t[i] == 0 && last)) {
            char saved = t[i];
            t[i] = 0;
            mkdir(t, 0777); /* EEXIST is fine */
            t[i] = saved;
        }
    }
}

void plat_file_mkparents(const char *mapped_path)
{
    LightLock_Lock(&g_lock);
    init_roots();
    mk_all(mapped_path, 0);
    LightLock_Unlock(&g_lock);
}

int plat_file_mkdir(const char *dir)
{
    char m[PM_MAX];
    struct stat st;
    int rc;
    LightLock_Lock(&g_lock);
    map_locked(dir, m, sizeof m);
    if (stat(m, &st) == 0) {
        rc = -1; /* exists, as _mkdir reports */
    } else {
        mk_all(m, 1);
        rc = stat(m, &st) == 0 ? 0 : -1;
    }
    LightLock_Unlock(&g_lock);
    return rc;
}

int plat_file_unlink(const char *path)
{
    char m[PM_MAX];
    plat_map_path(path, m, sizeof m);
    return unlink(m);
}

/* MSVC _splitpath: drive "X:", directory up to and including the last slash, name, extension from the
 * last '.' of the name. Output buffers are the CRT sizes (_MAX_DRIVE 3, others 256). */
void plat_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext)
{
    const char *p = path ? path : "";
    if (drive)
        drive[0] = 0;
    if (dir)
        dir[0] = 0;
    if (fname)
        fname[0] = 0;
    if (ext)
        ext[0] = 0;
    if (p[0] && p[1] == ':' && isalpha((unsigned char)p[0])) {
        if (drive) {
            drive[0] = p[0];
            drive[1] = ':';
            drive[2] = 0;
        }
        p += 2;
    }
    const char *last = NULL;
    for (const char *q = p; *q; q++)
        if (*q == '/' || *q == '\\')
            last = q;
    const char *name = last ? last + 1 : p;
    if (dir && last) {
        size_t n = (size_t)(last + 1 - p);
        if (n > 255)
            n = 255;
        memcpy(dir, p, n);
        dir[n] = 0;
    }
    const char *dot = NULL;
    for (const char *q = name; *q; q++)
        if (*q == '.')
            dot = q;
    size_t nl = dot ? (size_t)(dot - name) : strlen(name);
    if (fname) {
        if (nl > 255)
            nl = 255;
        memcpy(fname, name, nl);
        fname[nl] = 0;
    }
    if (ext && dot) {
        size_t el = strlen(dot);
        if (el > 255)
            el = 255;
        memcpy(ext, dot, el);
        ext[el] = 0;
    }
}

void plat_makepath(char *path, const char *drive, const char *dir, const char *fname, const char *ext)
{
    char *o = path;
    *o = 0;
    if (drive && drive[0]) {
        *o++ = drive[0];
        *o++ = ':';
    }
    if (dir && dir[0]) {
        size_t n = strlen(dir);
        memcpy(o, dir, n);
        o += n;
        if (o[-1] != '/' && o[-1] != '\\')
            *o++ = '\\';
    }
    if (fname) {
        size_t n = strlen(fname);
        memcpy(o, fname, n);
        o += n;
    }
    if (ext && ext[0]) {
        if (ext[0] != '.')
            *o++ = '.';
        size_t n = strlen(ext);
        memcpy(o, ext, n);
        o += n;
    }
    *o = 0;
}
