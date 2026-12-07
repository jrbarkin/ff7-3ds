/* file area: directory enumeration for the game's _findfirst/_findnext users (lib/file/direct.cpp).
 * The pattern keeps its Windows form ("dir\*.ext", "*.*", "*."); the directory part is mapped with
 * plat_map_path and listed with opendir/readdir. All matches are read at findfirst time. */
#include <ctype.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

#include "platform.h"
#include "win32/file.h"

typedef struct {
    char *name;
    unsigned attrib;
    unsigned long size;
} DirItem;

typedef struct {
    DirItem *items;
    int count;
    int next;
} DirState;

/* Case-insensitive glob with '*' and '?'. */
static int glob_match(const char *p, const char *s)
{
    while (*p) {
        if (*p == '*') {
            while (*p == '*')
                p++;
            if (!*p)
                return 1;
            for (; *s; s++)
                if (glob_match(p, s))
                    return 1;
            return glob_match(p, s);
        }
        if (!*s)
            return 0;
        if (*p != '?' && tolower((unsigned char)*p) != tolower((unsigned char)*s))
            return 0;
        p++;
        s++;
    }
    return *s == 0;
}

/* Windows treats a name without a dot as if it ended in one: "*.*" and "*." both match "readme". */
static int name_matches(const char *pat, const char *name)
{
    char tmp[300];
    if (!strchr(name, '.') && strlen(name) < sizeof tmp - 2) {
        strcpy(tmp, name);
        strcat(tmp, ".");
        name = tmp;
    }
    return glob_match(pat, name);
}

static void fill(struct _finddata_t *fd, const DirItem *it)
{
    memset(fd, 0, sizeof *fd);
    fd->attrib = it->attrib;
    fd->size = it->size;
    strncpy(fd->name, it->name, sizeof fd->name - 1);
}

long plat_findfirst(const char *pattern, struct _finddata_t *found)
{
    char pat[512], dirpart[512], mapped[512], full[640];
    snprintf(pat, sizeof pat, "%s", pattern ? pattern : "");
    char *slash = NULL;
    for (char *q = pat; *q; q++)
        if (*q == '/' || *q == '\\')
            slash = q;
    const char *wild = pat;
    if (slash) {
        int n = (int)(slash - pat);
        if (n == 0)
            n = 1; /* "\*.x": the root */
        memcpy(dirpart, pat, n);
        dirpart[n] = 0;
        wild = slash + 1;
    } else {
        strcpy(dirpart, ".");
    }
    plat_map_path(dirpart, mapped, sizeof mapped);

    DIR *d = opendir(mapped);
    if (!d)
        return -1;
    DirState *st = (DirState *)calloc(1, sizeof *st);
    int cap = 0;
    struct dirent *de;
    while (st && (de = readdir(d)) != NULL) {
        if (!name_matches(wild, de->d_name))
            continue;
        if (st->count == cap) {
            int ncap = cap ? cap * 2 : 32;
            DirItem *ni = (DirItem *)realloc(st->items, ncap * sizeof *ni);
            if (!ni)
                break;
            st->items = ni;
            cap = ncap;
        }
        DirItem *it = &st->items[st->count];
        it->name = strdup(de->d_name);
        if (!it->name)
            break;
        it->attrib = 0;
        it->size = 0;
        struct stat sb;
        snprintf(full, sizeof full, "%s/%s", mapped, de->d_name);
        if (stat(full, &sb) == 0) {
            if (S_ISDIR(sb.st_mode))
                it->attrib |= _A_SUBDIR;
            it->size = (unsigned long)sb.st_size;
        }
        st->count++;
    }
    closedir(d);
    if (!st || st->count == 0) {
        plat_findclose((long)st);
        return -1;
    }
    fill(found, &st->items[0]);
    st->next = 1;
    return (long)st;
}

int plat_findnext(long handle, struct _finddata_t *found)
{
    DirState *st = (DirState *)handle;
    if (!st || st->next >= st->count)
        return -1;
    fill(found, &st->items[st->next++]);
    return 0;
}

int plat_findclose(long handle)
{
    DirState *st = (DirState *)handle;
    if (!st)
        return -1;
    for (int i = 0; i < st->count; i++)
        free(st->items[i].name);
    free(st->items);
    free(st);
    return 0;
}
