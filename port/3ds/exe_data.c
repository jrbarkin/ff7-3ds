/* Fill the game's data tables from the player's ff7_en (exe_data.h). The exe is a PE32 file: each entry's virtual
 * address is mapped to a file offset through the section table. The tables are sorted by address, so one small
 * buffer streams through the data section once. Any problem stops the game: it must never run on zeroed or partial
 * data. */
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "exe_data.h"
#include "platform.h"

#define EXE_PATH "sdmc:/3ds/ff7-3ds/data/exe/ff7_en"
#define ADVICE "Run the builder from this release again\nand copy its folder to the SD card."
#define MAX_SECTIONS 16

typedef struct Section {
    uint32_t va, vsize, raw, rawsize;
} Section;

extern unsigned char xp_keyRows[][50] __asm__("g_MenuKeyConfigPromptLabels");
extern unsigned char xp_subEntries[] __asm__("g_SubmarineTableEntriesInit");

/* Where the port's tables differ from the exe's. */
const ExeDataPatch g_exeDataPatch[] = {
    /* PORT(input): the key config screen says "button" and "3DS", not "key" and "KEYBOARD". */
    {xp_keyRows[1], "Press [OK] to configure a button.", 0, 50},
    {xp_keyRows[2], "Now press the new button.", 0, 50},
    {xp_keyRows[17], "3DS", 0, 50},
    /* The submarine's alternate view (entry 4, camOffset: the depth of the view matrix's translation). The exe's .data
     * holds 0x600 at this address, but that is where the table lands, not where it comes from: the game's module start
     * (FF7 0x0077d030) builds the table on its stack (0x800 here, at 0x0078c4ef), copies it over 0x987220 (0x0078c862)
     * and reads only that copy. So the game runs with 0x800; 0x600 would draw that view from closer. */
    {xp_subEntries + 240, NULL, 0x800, 4},
};

static void apply_patches(void)
{
    unsigned i;
    for (i = 0; i < sizeof g_exeDataPatch / sizeof g_exeDataPatch[0]; i++) {
        const ExeDataPatch *p = &g_exeDataPatch[i];
        unsigned char *to = p->dst;
        if (p->text) {
            unsigned n;
            memset(to, 0, p->size);
            for (n = 0; p->text[n]; n++) {
                to[n] = (unsigned char)(p->text[n] - 0x20);
            }
            to[n] = 0xff;
        } else {
            memcpy(to, &p->value, p->size);
        }
    }
}

static int s_fd;
static unsigned char s_buffer[0x4000];
static uint32_t s_start, s_length; /* the file range in s_buffer */

static void bad(const char *what)
{
    plat_fatal("Game data: %s\n%s\n\n" ADVICE, what, EXE_PATH);
}

/* At least one byte of the file at `offset`: points into the buffer and returns how many of `size` are there. */
static uint32_t window(uint32_t offset, uint32_t size, const unsigned char **out)
{
    uint32_t have;
    if (offset < s_start || offset >= s_start + s_length) {
        int got = -1;
        if (lseek(s_fd, (off_t)offset, SEEK_SET) == (off_t)offset) {
            got = (int)read(s_fd, s_buffer, sizeof s_buffer);
        }
        if (got <= 0) {
            bad("the file is cut short");
        }
        s_start = offset;
        s_length = (uint32_t)got;
    }
    have = s_start + s_length - offset;
    *out = s_buffer + (offset - s_start);
    return have < size ? have : size;
}

static void read_at(uint32_t offset, void *dst, uint32_t size)
{
    unsigned char *to = dst;
    while (size != 0) {
        const unsigned char *from;
        uint32_t n = window(offset, size, &from);
        memcpy(to, from, n);
        to += n;
        offset += n;
        size -= n;
    }
}

static uint32_t read_u32(uint32_t offset)
{
    uint32_t v;
    read_at(offset, &v, 4);
    return v;
}

static uint16_t read_u16(uint32_t offset)
{
    uint16_t v;
    read_at(offset, &v, 2);
    return v;
}

static unsigned read_sections(Section *sections)
{
    uint32_t pe, base, at;
    unsigned count, i;

    if (read_u16(0) != 0x5a4d /* MZ */) {
        bad("this is not a Windows program");
    }
    pe = read_u32(0x3c);
    if (read_u32(pe) != 0x4550 /* PE */) {
        bad("this is not a Windows program");
    }
    count = read_u16(pe + 6);
    if (count == 0 || count > MAX_SECTIONS) {
        bad("this is not the\nexpected program");
    }
    base = read_u32(pe + 24 + 28);
    at = pe + 24 + read_u16(pe + 20);
    for (i = 0; i < count; i++, at += 40) {
        sections[i].vsize = read_u32(at + 8);
        sections[i].va = base + read_u32(at + 12);
        sections[i].rawsize = read_u32(at + 16);
        sections[i].raw = read_u32(at + 20);
    }
    return count;
}

static uint32_t s_crc_table[256];

static void crc_init(void)
{
    uint32_t i, k, c;
    for (i = 0; i < 256; i++) {
        c = i;
        for (k = 0; k < 8; k++) {
            c = c & 1 ? 0xedb88320u ^ (c >> 1) : c >> 1;
        }
        s_crc_table[i] = c;
    }
}

/* Carry on a CRC32: start with 0xffffffff, invert the result. */
static uint32_t crc_update(uint32_t c, const unsigned char *p, uint32_t size)
{
    while (size--) {
        c = s_crc_table[(c ^ *p++) & 0xff] ^ (c >> 8);
    }
    return c;
}

/* One run of bytes into its place. */
static void load_run(const Section *sections, unsigned count, const ExeDataEntry *e)
{
    uint32_t offset, in_file = 0;
    unsigned s;

    for (s = 0; s < count; s++) {
        uint32_t span = sections[s].vsize > sections[s].rawsize ? sections[s].vsize : sections[s].rawsize;
        if (e->va >= sections[s].va && e->va - sections[s].va + e->size <= span) {
            break;
        }
    }
    if (s == count) {
        bad("this is not the\nexpected program");
    }
    /* Past a section's bytes in the file, memory is zero. */
    offset = e->va - sections[s].va;
    if (offset < sections[s].rawsize) {
        in_file = sections[s].rawsize - offset < e->size ? sections[s].rawsize - offset : e->size;
        read_at(sections[s].raw + offset, e->dst, in_file);
    }
    memset((unsigned char *)e->dst + in_file, 0, e->size - in_file);
}

void plat_exe_data_load(void)
{
    Section sections[MAX_SECTIONS];
    const ExeDataEntry *e = g_exeDataTable;
    uint32_t began = plat_ticks_ms();
    uint32_t bytes = 0;
    unsigned count, i, r;

    s_fd = open(EXE_PATH, O_RDONLY);
    if (s_fd < 0) {
        bad("the file is missing");
    }
    crc_init();
    count = read_sections(sections);
    for (i = 0; i < g_exeDataArrayCount; i++) {
        uint32_t crc = 0xffffffffu;
        for (r = 0; r < g_exeDataCheck[i].runs; r++, e++) {
            load_run(sections, count, e);
            crc = crc_update(crc, e->dst, e->size);
            bytes += e->size;
        }
        if ((crc ^ 0xffffffffu) != g_exeDataCheck[i].crc) {
            bad("the file is damaged or from\nanother version");
        }
    }
    close(s_fd);
    apply_patches();
    plat_log("exe data: %u tables, %lu bytes in %lu ms", g_exeDataArrayCount, (unsigned long)bytes,
             (unsigned long)(plat_ticks_ms() - began));
}
