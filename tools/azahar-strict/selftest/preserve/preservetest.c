#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>

extern void fn_preserve(void *addr, u32 *after);
extern void fn_flush(void *addr);
extern char PRESERVE_ldm, PRESERVE_flush;

static void say(const char *s) {
    svcOutputDebugString(s, strlen(s));
    printf("%s\n", s);
}

/* Returns the number of mismatches; describes the first few. */
static int run(const char *label, unsigned char *buf, int off) {
    u32 after[13 + 32 + 1];
    memset(after, 0x5A, sizeof after);
    fn_preserve(buf + off, after);
    u32 exp[13 + 32 + 1];
    exp[0] = (u32)(buf + off);                       /* r1 */
    exp[1] = 0x22222222; exp[2] = 0x33333333;        /* r2, r3 */
    memcpy(&exp[3], buf + off, 8);                   /* r4, r5: little-endian words at addr */
    const u32 hi[] = {0x66666666, 0x77777777, 0x88888888, 0x99999999, 0xAAAAAAAA, 0xBBBBBBBB, 0xCCCCCCCC, 0xEEEEEEEE};
    memcpy(&exp[5], hi, sizeof hi);                  /* r6-r12, lr */
    for (int n = 0; n < 16; n++) {
        exp[13 + 2 * n] = 0xD0000A0Bu + ((u32)n << 20);
        exp[13 + 2 * n + 1] = 0xE0000C0Du + ((u32)n << 20);
    }
    exp[45] = 0x90000000;
    after[45] &= 0xF8000000;                         /* NZCVQ */
    int bad = 0;
    char b[200];
    for (int i = 0; i < 46; i++) {
        if (after[i] != exp[i]) {
            if (bad < 4) {
                snprintf(b, sizeof b, "PRESERVE %s mismatch word %d: got 0x%08lx want 0x%08lx", label, i,
                         (unsigned long)after[i], (unsigned long)exp[i]);
                say(b);
            }
            bad++;
        }
    }
    snprintf(b, sizeof b, "PRESERVE %s addr=0x%08lx result=%s mismatches=%d", label, (unsigned long)(buf + off),
             bad ? "FAIL" : "ok", bad);
    say(b);
    return bad;
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    unsigned char *buf = memalign(64, 256);
    for (int i = 0; i < 256; i++) buf[i] = (unsigned char)(i * 13 + 7);
    char b[120];
    snprintf(b, sizeof b, "PRESERVE pcs ldm=0x%08lx flush=0x%08lx", (unsigned long)&PRESERVE_ldm,
             (unsigned long)&PRESERVE_flush);
    say(b);
    int bad = 0;
    bad += run("misaligned-first", buf, 2);   /* far path, callback logs */
    bad += run("misaligned-again", buf, 6);   /* far path, callback returns early (pc already seen) */
    bad += run("aligned", buf, 8);            /* near path only */
    snprintf(b, sizeof b, "PRESERVE DONE result=%s", bad ? "FAIL" : "ok");
    say(b);
    fn_flush(buf + 1);
    while (aptMainLoop()) {
        gspWaitForVBlank();
        gfxSwapBuffers();
    }
    gfxExit();
    return 0;
}
