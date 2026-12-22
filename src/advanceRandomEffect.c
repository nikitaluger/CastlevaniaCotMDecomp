s32 scaleByRandom(u8);
void sub_080C31E8(void *, void *, u16, s32);
extern u8 gEffectVariantTable[];
extern u16 gEffectVariantParams[];
extern s32 gMenuScriptCallback;

/* Pick a random value through the range table, record it as a bit in the
 * actor's effect state, then dispatch the next bytecode script command. */
/**
 * Pick a random variant from the current effect group's choice table, record it as a used bit in the
 * group's 3-bit mask (resetting the mask once all variants are used) and dispatch the matching script
 * command with its parameter.
 */
void advanceRandomEffect(void *arg0) {
    u8 *actor = (u8 *)arg0;
    u8 *variantState = *(u8 **)(actor + 0x3C) + 0x48;
    u8 *variantTable = gEffectVariantTable;
    s32 zero;
    u8 variantIndex;
    s32 *callbackTable;

    variantIndex = scaleByRandom(variantTable[variantState[0x0A] * 4]) + 1;
    zero = 0;
    variantState[8] = variantIndex;
    variantState[8] = variantTable[variantState[0x0A] * 4 + variantState[8]];
    variantState[0x0A] = (1 << variantState[8]) | variantState[0x0A];
    if ((u8)variantState[0x0A] == 7) {
        variantState[0x0A] = zero;
    }
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x17) = zero;
    callbackTable = &gMenuScriptCallback;
    sub_080C31E8(actor + 0x18, actor + 0x22, gEffectVariantParams[variantState[8]], *callbackTable);
}
