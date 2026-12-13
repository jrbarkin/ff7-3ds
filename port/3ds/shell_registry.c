/* Shell area: the settings table that stands in for the Windows registry.
 *
 * Seeded with what a default English install of FF7 would have, then overlaid with
 * sdmc:/3ds/ff7-3ds/registry.txt when present; every write is saved back to that file.
 * Handles returned by shell_reg_open are small indices into the key table (1-based).
 *
 * Defaults (value: meaning):
 *   Software\Square Soft, Inc.\Final Fantasy VII
 *     AppPath    = "sdmc:/3ds/ff7-3ds/"            install root (ff7config.exe is never run)
 *     DataPath   = "sdmc:/3ds/ff7-3ds/data/"       Steam Edition ff7/workingdir/data
 *     MoviePath  = "sdmc:/3ds/ff7-3ds/data/movies/"
 *     DataDrive  = "sdmc:/3ds/ff7-3ds/data/"       the "CD": same tree, so every disc check passes
 *     FullInstall= 1                               CdDataPath = DataPath
 *     (Sound/Midi "ON"/"OFF" values are absent: the game treats absent as ON.)
 *   ...\1.00\Graphics
 *     DD_GUID    = 16 zero bytes                   no specific DirectDraw device (present, so no config run)
 *     Driver     = 1 (MAIN_REGISTRY_DRIVER_DIRECT3D): the 3DS back end binds the hardware driver slot
 *     Mode       = 2 (640x480 UI layout; the 3DS top screen is 400x240, gfx scales)
 *     Options    = 0
 *   ...\1.00\Sound
 *     Sound_GUID = 16 zero bytes, Options = 0 (no inverted pan), SFXVolume = 100
 *   ...\1.00\Midi
 *     MIDI_DeviceID = 0, Options = 0, MIDI_data = "GENERAL_MIDI", MusicVolume = 100
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <3ds.h>

#include "platform.h"
#include "win32/shell.h"

#define APP_KEY "Software\\Square Soft, Inc.\\Final Fantasy VII"
#define GFX_KEY APP_KEY "\\1.00\\Graphics"
#define SND_KEY APP_KEY "\\1.00\\Sound"
#define MIDI_KEY APP_KEY "\\1.00\\Midi"

#define MAX_VALUES 48
#define MAX_DATA 260
#define MAX_KEYS 8

typedef struct {
    int key; /* index into g_keys */
    char name[24];
    DWORD type;
    DWORD size;
    unsigned char data[MAX_DATA];
    int used;
} RegValue;

static const char *g_keys[MAX_KEYS] = {APP_KEY, GFX_KEY, SND_KEY, MIDI_KEY};
static const int g_key_count = 4;
static RegValue g_values[MAX_VALUES];
static int g_loaded;
static LightLock g_lock;

static RegValue *find_value(int key, const char *name)
{
    int i;
    for (i = 0; i < MAX_VALUES; i++) {
        if (g_values[i].used && g_values[i].key == key && strcmp(g_values[i].name, name) == 0) {
            return &g_values[i];
        }
    }
    return 0;
}

static RegValue *put_value(int key, const char *name, DWORD type, const void *data, DWORD size)
{
    RegValue *v = find_value(key, name);
    int i;

    if (size > MAX_DATA || strlen(name) >= sizeof v->name) {
        return 0;
    }
    if (!v) {
        for (i = 0; i < MAX_VALUES && g_values[i].used; i++) {
        }
        if (i == MAX_VALUES) {
            return 0;
        }
        v = &g_values[i];
        memset(v, 0, sizeof *v);
        v->used = 1;
        v->key = key;
        strcpy(v->name, name);
    }
    v->type = type;
    v->size = size;
    if (size) {
        memcpy(v->data, data, size);
    }
    return v;
}

static void put_str(int key, const char *name, const char *s)
{
    put_value(key, name, REG_SZ, s, (DWORD)strlen(s) + 1);
}

static void put_dword(int key, const char *name, DWORD d)
{
    put_value(key, name, REG_DWORD, &d, 4);
}

static void seed_defaults(void)
{
    static const unsigned char zero16[16] = {0};
    char path[MAX_DATA];
    const char *root = plat_root_dir();
    const char *data = shell_data_dir();

    put_str(0, "AppPath", root);
    put_str(0, "DataPath", data);
    snprintf(path, sizeof path, "%smovies/", data);
    put_str(0, "MoviePath", path);
    put_str(0, "DataDrive", data);
    put_dword(0, "FullInstall", 1);

    put_value(1, "DD_GUID", REG_BINARY, zero16, 16);
    put_dword(1, "Driver", 1);
    put_dword(1, "Mode", 2);
    put_dword(1, "Options", 0);

    put_value(2, "Sound_GUID", REG_BINARY, zero16, 16);
    put_dword(2, "Options", 0);
    put_dword(2, "SFXVolume", 100);

    put_dword(3, "MIDI_DeviceID", 0);
    put_dword(3, "Options", 0);
    put_str(3, "MIDI_data", "GENERAL_MIDI");
    put_dword(3, "MusicVolume", 100);
}

static void hex_encode(const unsigned char *d, DWORD n, char *out)
{
    static const char digits[] = "0123456789abcdef";
    DWORD i;
    for (i = 0; i < n; i++) {
        out[i * 2] = digits[d[i] >> 4];
        out[i * 2 + 1] = digits[d[i] & 15];
    }
    out[n * 2] = 0;
}

static int hex_nibble(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

/* File format, one value per line: <key index> <type> <name> <hex data> */
static void save_file(void)
{
    FILE *f = fopen("sdmc:/3ds/ff7-3ds/registry.txt", "w");
    char hex[MAX_DATA * 2 + 1];
    int i;
    if (!f) {
        return;
    }
    for (i = 0; i < MAX_VALUES; i++) {
        if (g_values[i].used) {
            hex_encode(g_values[i].data, g_values[i].size, hex);
            fprintf(f, "%d %lu %s %s\n", g_values[i].key, (unsigned long)g_values[i].type, g_values[i].name, hex);
        }
    }
    fclose(f);
}

static void load_file(void)
{
    FILE *f = fopen("sdmc:/3ds/ff7-3ds/registry.txt", "r");
    char line[MAX_DATA * 2 + 80];
    if (!f) {
        return;
    }
    while (fgets(line, sizeof line, f)) {
        int key;
        unsigned long type;
        char name[24];
        char hex[MAX_DATA * 2 + 2];
        unsigned char data[MAX_DATA];
        size_t len, i;

        hex[0] = 0;
        if (sscanf(line, "%d %lu %23s %520s", &key, &type, name, hex) < 3 || key < 0 || key >= g_key_count) {
            continue;
        }
        len = strlen(hex) / 2;
        if (len > MAX_DATA) {
            continue;
        }
        for (i = 0; i < len; i++) {
            int hi = hex_nibble(hex[i * 2]), lo = hex_nibble(hex[i * 2 + 1]);
            data[i] = (unsigned char)(((hi < 0 ? 0 : hi) << 4) | (lo < 0 ? 0 : lo));
        }
        put_value(key, name, (DWORD)type, data, (DWORD)len);
    }
    fclose(f);
}

static void ensure_loaded(void)
{
    if (!g_loaded) {
        g_loaded = 1;
        LightLock_Init(&g_lock);
        seed_defaults();
        load_file();
    }
}

long shell_reg_open(const char *subkey, HKEY *out)
{
    int i;
    ensure_loaded();
    for (i = 0; i < g_key_count; i++) {
        if (strcasecmp(subkey, g_keys[i]) == 0) {
            *out = (HKEY)(intptr_t)(i + 1);
            return 0;
        }
    }
    *out = 0;
    return 2; /* ERROR_FILE_NOT_FOUND */
}

long shell_reg_query(HKEY key, const char *name, DWORD *type, void *data, DWORD *size)
{
    int k = (int)(intptr_t)key - 1;
    RegValue *v;
    long rc = 2;

    ensure_loaded();
    if (k < 0 || k >= g_key_count) {
        return 6; /* ERROR_INVALID_HANDLE */
    }
    LightLock_Lock(&g_lock);
    v = find_value(k, name);
    if (v) {
        if (type) {
            *type = v->type;
        }
        if (data && size) {
            if (*size < v->size) {
                *size = v->size;
                rc = 234; /* ERROR_MORE_DATA */
            } else {
                memcpy(data, v->data, v->size);
                *size = v->size;
                rc = 0;
            }
        } else {
            if (size) {
                *size = v->size;
            }
            rc = 0;
        }
    }
    LightLock_Unlock(&g_lock);
    return rc;
}

long shell_reg_set(HKEY key, const char *name, DWORD type, const void *data, DWORD size)
{
    int k = (int)(intptr_t)key - 1;
    long rc;

    ensure_loaded();
    if (k < 0 || k >= g_key_count) {
        return 6;
    }
    LightLock_Lock(&g_lock);
    rc = put_value(k, name, type, data, size) ? 0 : 8; /* ERROR_NOT_ENOUGH_MEMORY */
    if (rc == 0) {
        save_file();
    }
    LightLock_Unlock(&g_lock);
    return rc;
}

long shell_reg_delete(HKEY key, const char *name)
{
    int k = (int)(intptr_t)key - 1;
    RegValue *v;
    long rc = 2;

    ensure_loaded();
    if (k < 0 || k >= g_key_count) {
        return 6;
    }
    LightLock_Lock(&g_lock);
    v = find_value(k, name);
    if (v) {
        v->used = 0;
        save_file();
        rc = 0;
    }
    LightLock_Unlock(&g_lock);
    return rc;
}

long shell_reg_close(HKEY key)
{
    (void)key;
    return 0;
}

/* PORT(pace): the frame pacer's starting mode (gfx_c3d.cpp, docs/performance-logging.md "Frame pacing"). Not a game
 * value and not in the defaults. Absent or 1: pace=vblank, the default since the 2026-12-12 hardware A/B (battles
 * 14.07 -> 14.96 fps, every frame on 4 vblanks against 72%). The line "1 4 Pace 00000000" in registry.txt (Graphics
 * key, REG_DWORD 0) starts in pace=game, the old double pacer. */
int plat_config_pace(void)
{
    RegValue *v;
    int pace = 1;
    ensure_loaded();
    LightLock_Lock(&g_lock);
    v = find_value(1, "Pace");
    if (v && v->type == REG_DWORD && v->size == 4) {
        pace = (int)((uint32_t)v->data[0] | (uint32_t)v->data[1] << 8 | (uint32_t)v->data[2] << 16 | (uint32_t)v->data[3] << 24);
    }
    LightLock_Unlock(&g_lock);
    return pace == 1;
}

int plat_config_dword(const char *name, int def)
{
    RegValue *v;
    int r = def;
    ensure_loaded();
    LightLock_Lock(&g_lock);
    v = find_value(1, name);
    if (v && v->type == REG_DWORD && v->size == 4) {
        r = (int)((uint32_t)v->data[0] | (uint32_t)v->data[1] << 8 | (uint32_t)v->data[2] << 16 |
                  (uint32_t)v->data[3] << 24); /* unsigned shifts: a top byte >= 0x80 is no longer undefined */
    }
    LightLock_Unlock(&g_lock);
    return r;
}
