/* @unit 0C010F3C-0C011088 -pic=1 -macsave=1 +r01 +resfffd */
/* DRAFT, not linked. bootSelectDevice: exact with our changed scheduler rule only (docs/boot-scheduler-rule.md). The second case sets
   its pointers in the order of the first: the other order differs in two bytes, which fcmp does not show */
/* The boot code, second part: the debug device (one byte register every four bytes). */
#define P2 0xa0000000                       /* the uncached area */
#define CALL(f) ((int (*)())((unsigned int)(f) | P2))

/* the debug device: one byte register every four bytes */
typedef struct { volatile char r0, p0[3], r4, p4[3], r8, p8[3], r12, p12[3], r16, p16[3], r20, p20[3], r24, p24[3], r28, p28[3],
                 r32, p32[3], r36, p36[3], r40, p40[3], r44, p44[3], r48, p48[3], r52, p52[3], r56, p56[3], r60, p60[3]; } REG;
typedef struct { struct { volatile char v; char pad[3]; } r[16]; } TABLE;    /* the same, by number */
extern REG *D_ac00f728, *D_ac00f72c, *D_ac00f730;
extern TABLE *D_ac00f734;
#define R(o) D_ac00f728->r##o
#define RD(o) D_ac00f72c->r##o
#define RC(o) D_ac00f730->r##o
extern void *D_ac00f704;                    /* a text about this program */

void bootDevInit(void), bootDevCommand(void);
int bootDevCheckStatus(void);
void bootDevRead16(), bootDevRecv(), bootDevSend(), bootDevReset(void), bootParsePacket(), bootDevSetReg(), bootInitTables(void);
int bootDevWaitReady(), bootDevWaitNotBusy(), bootDevWaitBusy();

extern int D_ac00f718;                      /* which device */
#define IO(a) (*(volatile int *)(a))

int bootSelectDevice(int k)
{
    int v;
    switch (D_ac00f718) {
    case 1:
        D_ac00f728 = (REG *)0xa05f7080;
        D_ac00f72c = (REG *)0xa05f70c0;
        D_ac00f730 = (REG *)0xa05f70c0;
        D_ac00f734 = (TABLE *)0xa05f70c0;
        break;
    case 2:
        D_ac00f728 = (REG *)0xa3010000;
        D_ac00f72c = (REG *)0xa3010040;
        D_ac00f730 = (REG *)0xa3010040;
        D_ac00f734 = (TABLE *)0xa3010040;
        break;
    }
    if (D_ac00f718 == 1) {
        IO(0xa05f7490) = 0x511;
        IO(0xa05f7494) = 0x511;
        IO(0xa05f74a0) = 5;
        v = IO(0xa05f707c);
        IO(0xa05f707c) = v | 8;
    }
    R(60) = 0xc0;
    RC(0) = 11;
    RC(4) = k;
    RC(8) = 0x43;
    RC(12) = 0;
    RC(16) = 0;
    RC(20) = 0;
    RC(24) = 0;
    RC(28) = 1;
    RC(32) = 64;
    RC(36) = 0;
    RC(40) = 51;
    RC(44) = 0;
    RC(48) = 4;
    RC(52) = 0;
    RC(60) = 0;
    R(20) = 0x43;
    if (CALL(bootDevWaitReady)()) return 1;
    R(60) = 0;
    CALL(bootInitTables)();
    return 0;
}
