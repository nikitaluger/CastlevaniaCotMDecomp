extern s32 scaleByRandom(s32);
void sub_080C31E0(void *, s32);
void invokeScriptStep(void *, void *, s32);
struct WorkState { u8 pad[0xEC]; u16 flipFlags; };

/* AI script step: reset the work state's phase and sprite-flip flag, pick a small
 * random counter (2 or 3), set the motion state, then advance the script and
 * dispatch the next handler. */
/**
 * Script step: reset motion phase/flip state, pick a random counter (2-3), set motion timer to 0x60,
 * then advance and dispatch the next script command.
 */
void scriptStepInitMotionStateAndAdvance(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *motionPhase;
    u8 *scriptPtr;
    s32 *scriptCallbacks;
    u32 randomCount;

    motionPhase = work;
    motionPhase += 0xEE;
    *motionPhase = 0;
    motionPhase += 1;
    *motionPhase = 2;
    ((struct WorkState *)work)->flipFlags = 0x10 & *(u16 *)(sprite + 2);
    randomCount = scaleByRandom(2);
    randomCount += 2;
    *(u8 *)(work + 0x121) = (u8)randomCount;
    *(u32 *)(work + 0x114) = 0x60;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    scriptCallbacks = (s32 *)0x08671BB0;
    scriptPtr = self + 0x18;
    invokeScriptStep(scriptPtr, self + 0x22, *scriptCallbacks);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    scriptPtr += *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(s32 *)(*(u32 *)(self + 0x14) + *(u8 *)scriptPtr * 4));
}
