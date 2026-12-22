extern void setAnimationFrame(void *, void *, s32, s32);
extern void copyBytes(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/**
 * Apply the animation frame selected by the actor's state byte, then advance one
 * script step: clear the step flag, run the step callback, bump the flag and
 * dispatch the new step's handler from the actor's per-step function table.
 */
void updateActorAnimationAndScript(void *actor)
{
    u8 *self = (u8 *)actor;
    s16 frameIdBuf[4];
    void *sprite = *(void **)(self + 0x38);
    u8 *animState = *(u8 **)(self + 0x3C) + 0x34;
    u8 *stepEntry;
    s32 *scriptCallbacks;

    copyBytes(frameIdBuf, (void *)0x080CF3AC, 8);
    setAnimationFrame(sprite, animState, ((s16 *)frameIdBuf)[*(u8 *)(self + 0x8C)], 0);
    *(u8 *)((s16)*(u16 *)(self + 0x22) * 2 + self + 0x19) = 0;
    scriptCallbacks = (s32 *)0x08671BB0;
    stepEntry = self + 0x18;
    invokeScriptStep(stepEntry, self + 0x22, *scriptCallbacks);
    *(u8 *)((s16)*(u16 *)(self + 0x22) * 2 + self + 0x19) += 1;
    stepEntry += (s16)*(u16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)stepEntry * 4));
}
