#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

/* Each case is a global label inside an ARM-mode asm function taking r0 = address. */
#define CASES(X) \
 X(ldr,OK,2) X(str,OK,2) X(ldrh,OK,3) X(strh,OK,3) X(ldrsh,OK,3) \
 X(ldrd,FAULT,2) X(strd,FAULT,2) X(ldm,FAULT,2) X(stm,FAULT,2) \
 X(vldr_s,FAULT,2) X(vstr_s,FAULT,2) X(vldr_d,FAULT,2) X(vstr_d,FAULT,2) \
 X(vldm,FAULT,2) X(vstm,FAULT,2) X(ldrex,FAULT,2) X(strex,FAULT,2) \
 X(ldrexd,FAULT,4) X(strexd,FAULT,4) X(ldrexh,FAULT,1)

#define DECL(n,e,o) extern void fn_##n(void *); extern char ALIGNTEST_##n;
CASES(DECL)

static void say(const char *name, const char *expect, void *pc, void *addr) {
    char b[160];
    int n = snprintf(b, sizeof b, "ALIGNTEST %s expect=%s pc=0x%08lx addr=0x%08lx",
                     name, expect, (unsigned long)pc, (unsigned long)addr);
    svcOutputDebugString(b, n);
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    unsigned char *buf = memalign(64, 256);
    memset(buf, 0, 256);
#define RUN(n,e,o) say(#n, #e, &ALIGNTEST_##n, buf + (o)); fn_##n(buf + (o));
    CASES(RUN)
    svcOutputDebugString("ALIGNTEST DONE", 14);
    printf("ALIGNTEST DONE\n");
    while (aptMainLoop()) {
        gspWaitForVBlank();
        gfxSwapBuffers();
    }
    gfxExit();
    return 0;
}
