/* @unit 0C010C18-0C010D20 -pic=1 -macsave=1 +r01 +resfffd */
/* bootInitBuffers, exact only with our changed compiler rule (docs/boot-scheduler-rule.md). The last function of ct1_0c010100.c:
   boot_rule.py appends it there. */
#define P2 0xa0000000                       /* the uncached area */
#define CALL(f) ((int (*)())((unsigned int)(f) | P2))
#define COPY ((void (*)(int *, int *, int))((unsigned int)bootCopyWords | P2))
extern unsigned int D_8c00fa18;
void bootSaveCause(), bootCopyWords(int *to, int *from, int n);
typedef struct { int w[8][128]; } TASKS;       /* eight tasks, 128 words each: 15 SP, 28 VBR, 29 SSR, 30 SPC, 49 FPSCR */
extern TASKS D_8c00e000;
#define T D_8c00e000                        /* the first is copied to the others */
extern int D_8c00f400;
void bootInitBuffers(void)
{
    int i;

    for (i = 0; i < 66; i++) T.w[0][i] = 0;
    T.w[0][28] = (int)&D_8c00f400;
    T.w[0][29] = 0x600000e0;
    T.w[0][49] = 0x00040001;
    for (i = 1; i < 8; i++) COPY((int *)&T + i * 128, (int *)&T, 128);
    for (i = 0; i < 8; i++) {
        ((int *)((int)&T.w[0][15]))[i * 128] = (int)&T + (i + 1) * 512;
        ((int *)((int)&T.w[0][30]))[i * 128] = (int)((int *)&T + i * 128 + 72);
        ((int *)((int)&T))[i * 128 + 72] = 0x7001affe | (i << 24);
    }
    T.w[0][15] = 0x0c00f400;
    *(TASKS **)0x8c00f520 = &T;
    D_8c00fa18 = 0;
    *(TASKS **)0x8c00fa1c = &T;
    CALL(bootSaveCause)();
}
