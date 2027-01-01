/* Shinobi library, SG_SYBT (boot): C by consolesplayingconsoles, written from the disassembly.
   From https://github.com/consolesplayingconsoles/crazy-taxi-decomp; see CREDITS.md. */

extern unsigned char syBtFlagA;
extern unsigned char syBtFlagB;
extern void syBtEntry(void);
extern unsigned int syBtHookSlot;
extern void (*syBtVector)(int);

void syBtExit(void)
{
    if (syBtFlagA == 1) {
        if (syBtFlagB == 1) {
            syBtEntry();
        } else {
            syBtHookSlot = 0x8C008000;
            syBtVector(3);
        }
    } else {
        syBtVector(1);
    }
}
