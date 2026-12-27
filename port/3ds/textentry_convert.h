/* Pure-C name text conversion for the 3DS keyboard naming flow (area: textentry).
 * No libctru or game headers, so tools/name_check.py --selftest builds it with the host cc.
 *
 * FF7 glyph g is ASCII g+0x20 for printable ASCII ' '..'~' (glyphs 0x00..0x5E). Everything else
 * is rejected: DEL, controls, non-ASCII UTF-8 (the font's Latin-1 letters are left out because
 * port/3ds/ui_state.cpp drops glyphs above 0x5E, see docs/text-entry.md) and so any byte that
 * could become a text control code (0xE0 and up) or the 0xFF terminator. */
#ifndef FF7_3DS_TEXTENTRY_CONVERT_H
#define FF7_3DS_TEXTENTRY_CONVERT_H

#ifdef __cplusplus
extern "C" {
#endif

#define TE_NAME_MAX 9      /* characters 0..8 */
#define TE_CHOCOBO_MAX 6   /* chocobo */
#define TE_GLYPH_MAX 0x5E  /* highest accepted glyph */

#define TE_FLAG_STRIPPED 1   /* at least one character was not allowed and was dropped */
#define TE_FLAG_TRUNCATED 2  /* text was longer than maxLen and was cut */

/* 1 if the ASCII code is accepted (0x20..0x7E). */
int te_char_ok(unsigned c);
/* 1 if every byte of the UTF-8 string is an accepted ASCII character. */
int te_text_valid(const char *utf8);
/* Convert UTF-8 to FF7 glyphs. Writes at most maxLen glyphs plus a 0xFF terminator to out (room for
 * maxLen+1 bytes), returns the glyph count and ORs TE_FLAG_* into *flags (may be NULL). */
int te_utf8_to_glyphs(const char *utf8, int maxLen, unsigned char *out, int *flags);
/* 1 if the n glyphs are empty or all spaces. */
int te_glyphs_blank(const unsigned char *glyphs, int n);
/* FF7 glyphs (stopped by 0xFF or maxLen) to a UTF-8 string. Glyphs above TE_GLYPH_MAX are dropped.
 * Returns the length; out always gets a terminator when cap > 0. */
int te_glyphs_to_utf8(const unsigned char *glyphs, int maxLen, char *out, int cap);

#ifdef __cplusplus
}
#endif
#endif
