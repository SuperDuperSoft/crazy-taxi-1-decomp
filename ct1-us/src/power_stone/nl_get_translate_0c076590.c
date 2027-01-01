/* @unit 0C076590-0C0765A0 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_get_translate.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: this file holds inline assembly, taken from the source above. The original was assembly too: the compiler writes FRCHG only around the 16 moves
   of a builtin, and here it stands around other code. See docs/assembly-origin.md. */
#pragma inline_asm(store_matrix_translation)
static void store_matrix_translation(float *output) {
    ADD #12,R4
    FRCHG
    FMOV.S FR14,@-R4
    FMOV.S FR13,@-R4
    FMOV.S FR12,@-R4
    FRCHG
}
void nlGetTranslate(float *output) { store_matrix_translation(output); }
