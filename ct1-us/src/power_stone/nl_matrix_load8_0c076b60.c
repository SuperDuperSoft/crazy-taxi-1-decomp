/* @unit 0C076B60-0C076B88 +r32 +abs=_nl_matrix_stacks=0C2B067C */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/sdk/nl_matrix_load8.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
/* ASM: only load_pairs is inline assembly, taken from the source above; the test before it is C. The original had inline assembly here too: the compiler
   puts the constant in the middle of so small a function only in front of inline assembly. See docs/assembly-origin.md. */
typedef struct { int unknown[2]; float *top; } MatrixStack;
extern MatrixStack nl_matrix_stacks;

/* FMOV.S with odd registers moves the pairs XD0 to XD14 of the second bank while FSCHG is on. */
#pragma inline_asm(load_pairs)
static void load_pairs(const float *in)
{
    FSCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR15
    FSCHG
}

/* the current matrix = in; no address: take it from the matrix stack */
void nlLoadMatrix8(const float *in)
{
    MatrixStack *stack;

    if (!in) {
        stack = &nl_matrix_stacks;
        in = stack->top;
        if (0U)             /* dead code, but it counts for the register choice */
            stack = 0;
    }
    load_pairs(in);
}
