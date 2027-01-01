/* @unit 0C077A10-0C077A5C +r32 -align16 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_unit.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. nlUnitMatrix was assembly in the original too: between its two FSCHG it moves one
   register into another (FMOV FRm,FRn after one FSCHG, which no Dreamcast SHC is known to write from C (rule fschg-register-moves in
   docs/assembly-origin.md)). For the others, the original was assembly too: in nlUnitRotation the compiler writes FRCHG only around the 16
   moves of a builtin, and here it stands around other code. See docs/assembly-origin.md. */
/* Write the identity directly to the extension bank in register pairs. */
#pragma inline_asm(load_extension_identity)
static void load_extension_identity(void)
{
    FSCHG
    FLDI0 FR0
    FLDI0 FR1
    FLDI0 FR2
    FLDI1 FR3
    FMOV DR0,XD2
    FMOV DR0,XD6
    FMOV DR0,XD8
    FMOV DR0,XD12
    FLDI1 FR0
    FMOV DR0,XD0
    FMOV DR0,XD10
    FMOV DR2,XD4
    FMOV DR2,XD14
    FSCHG
    NOP
}

void nlUnitMatrix(void)
{
    load_extension_identity();
}

#pragma inline_asm(load_extension_identity_3x3)
static void load_extension_identity_3x3(void)
{
    FRCHG
    FLDI1 FR0
    FLDI0 FR1
    FLDI0 FR2
    FLDI0 FR4
    FLDI1 FR5
    FLDI0 FR6
    FLDI0 FR8
    FLDI0 FR9
    FLDI1 FR10
    FRCHG
    NOP
}

void nlUnitRotation(void)
{
    load_extension_identity_3x3();
}
