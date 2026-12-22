void playSound(s32);
void setObjectAnimationFrame(void *, void *, s32, s32);
void _call_via_r1(void *, void *);
void invokeScriptStep(void *, void *, s32);

/* Starts a short scripted effect: plays sound 0x18A, clears a byte in the work
 * object's resource block, plays animation frame 0x28, then clears the step
 * byte, runs the script interpreter and dispatches the new step's handler. */
void startScriptEffect(void *arg0)
{
    u8 *self = arg0;
    u8 *state;
    void *animHandle;
    u8 *animTrack;
    u8 *stepPtr;
    s32 *callbackTable;

    animHandle = *(void **)(self + 0x38);
    state = *(u8 **)(self + 0x3C);
    animTrack = state + 0x34;
    playSound(0xC5 << 1);
    *(u8 *)(*(u8 **)(state + 0x28) + 1) = 0;
    setObjectAnimationFrame(animHandle, animTrack, 0x28, 0);

    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    callbackTable = (s32 *)0x08671BB0;
    stepPtr = self + 0x18;
    invokeScriptStep(stepPtr, self + 0x22, *callbackTable);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    stepPtr = stepPtr + *(s16 *)(self + 0x22) * 2;
    _call_via_r1(self, *(void **)((u32)*stepPtr * 4 + *(u32 *)(self + 0x14)));
}
