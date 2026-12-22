extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, s32);
extern u8 gMainWorkspace[];

/* Actor script step: when the actor's state byte (self+0x4C) is nonzero, set the
 * sprite highlight bit 0x40, clear self+0x50, and advance the script (clear the
 * step flag, run the step callback, bump the flag, dispatch the step's handler).
 * When the state is zero, clear the global flag at gMainWorkspace+0x18BC and clear
 * the sprite highlight bit. */
/**
 * Run one step of an actor's command script: when the actor is active (state byte at +0x4C nonzero),
 * set the sprite highlight bit, clear the step flag, advance the script pointer and dispatch the
 * step's handler; when inactive, clear the global script flag and the sprite highlight bit.
 */
void runActorScriptStep(void *actor) {
    u8 *self = actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 scriptState = *(u8 *)(self + 0x4C);
    if (scriptState != 0) {
        u8 *spriteFlags = sprite + 0x2A;
        u8 oldFlags = *spriteFlags;
        u32 newFlags;
        u8 zero;
        s16 stepIndex;
        u8 *stepEntry;
        s32 *scriptCallbacks;
        newFlags = 0x40;
        zero = 0;
        newFlags |= oldFlags;
        *spriteFlags = (u8)newFlags;
        *(u8 *)(self + 0x50) = zero;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = zero;
        scriptCallbacks = (s32 *)0x08671BB0;
        stepEntry = self + 0x18;
        invokeScriptStep(stepEntry, self + 0x22, *scriptCallbacks);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepEntry += stepIndex * 2;
        {
            u8 command = *stepEntry;
            s32 *handlerTable = *(s32 **)(self + 0x14);
            sub_080C31E0(self, handlerTable[command]);
        }
    } else {
        u32 workspace = (u32)gMainWorkspace;
        *(u16 *)(workspace + 0x18BC) = scriptState;
        *(u8 *)(sprite + 0x2A) &= 0xBF;
    }
}
