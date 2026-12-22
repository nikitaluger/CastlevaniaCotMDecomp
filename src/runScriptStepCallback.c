extern s32 setAnimationFrame(s32, u8 *, s32, s32);
extern s32 stepAnimationTrack(s32, u8 *);
extern s32 moveEntityWithCollision(u8 *, s32);
extern s32 copyPoseAttrs(s32, s32);
extern s32 playSoundPeriodically(s32, u8 *, s32);
extern s32 releaseHeldObject(u8 *);
extern void invokeScriptStep(void *, void *, s32);

/* Script-step callback: plays a periodic sound and updates companion/motion
 * state; when a control flag is set it copies a four-halfword data block onto a
 * target object, sets a timer, resets the step and redirects the script. */
/**
 * Per-frame script-step callback for a scripted entity: plays a periodic sound, moves the entity with
 * collision, advances the companion's animation track and releases any held object. When the
 * work-state control flag is set, it copies a pose attribute record onto the entity's render part,
 * starts a 300-frame timer, clears the current step's timer and redirects the script through the
 * script callback table.
 */
void runScriptStepCallback(u8 *self) {
    u8 *companion = *(u8 **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *stateArg = work + 0x34;
    s32 *callbackTable;

    playSoundPeriodically(0x18C, self + 0x7C, 0x0F);
    moveEntityWithCollision(work, 0x4000);
    stepAnimationTrack(companion, stateArg);
    releaseHeldObject(self);
    if (*(u8 *)stateArg & 0x02) {
        u16 *stepTimer;
        u8 zero;
        u16 timerReload;
        setAnimationFrame(companion, stateArg, 0x28, 1);
        copyPoseAttrs(*(s32 *)(work + 0x28), 0x08102D2C);
        stepTimer = (u16 *)(self + 0x74);
        zero = 0;
        timerReload = 0x12C;
        *stepTimer = timerReload;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
    }
}
