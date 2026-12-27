/* Pure-C name text conversion (see textentry_convert.h). */
#include "textentry_convert.h"

int te_char_ok(unsigned c) { return c >= 0x20 && c <= 0x7E; }

int te_text_valid(const char *s) {
    for (; *s; s++)
        if (!te_char_ok((unsigned char)*s)) return 0;
    return 1;
}

int te_utf8_to_glyphs(const char *utf8, int maxLen, unsigned char *out, int *flags) {
    int n = 0, fl = 0;
    const unsigned char *p = (const unsigned char *)utf8;
    while (*p) {
        unsigned c = *p++;
        if (c >= 0x80) { /* skip the whole multi-byte sequence */
            while ((*p & 0xC0) == 0x80) p++;
            fl |= TE_FLAG_STRIPPED;
            continue;
        }
        if (!te_char_ok(c)) { fl |= TE_FLAG_STRIPPED; continue; }
        if (n >= maxLen) { fl |= TE_FLAG_TRUNCATED; break; }
        out[n++] = (unsigned char)(c - 0x20);
    }
    out[n] = 0xFF;
    if (flags) *flags |= fl;
    return n;
}

int te_glyphs_blank(const unsigned char *g, int n) {
    for (int i = 0; i < n; i++)
        if (g[i] != 0) return 0;
    return 1;
}

int te_glyphs_to_utf8(const unsigned char *g, int maxLen, char *out, int cap) {
    int n = 0;
    if (cap <= 0) return 0;
    for (int i = 0; i < maxLen && g[i] != 0xFF && n < cap - 1; i++)
        if (g[i] <= TE_GLYPH_MAX) out[n++] = (char)(g[i] + 0x20);
    out[n] = 0;
    return n;
}
