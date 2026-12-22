extern s32 setAnimationFrame(s32, u8 *, s32, s32);
extern s32 stepAnimationTrack(s32, u8 *);
extern s32 moveEntityWithCollision(u8 *, s32);
extern s32 playSoundPeriodically(s32, u8 *, s32);
extern s32 releaseHeldObject(u8 *);
extern void invokeScriptStep(void *, void *, s32);

struct ScriptStepObj {
    u8 pad0[0x22];
    s16 stepIndex;
    u8 pad24[0x38 - 0x24];
    u8 *sprite;
    u8 *work;
    u8 pad40[0x74 - 0x40];
    u16 countdown;
    u8 pad76[0x7c - 0x76];
    u8 soundCounter;
};

/* Script-step callback: each tick plays a periodic cue, moves the work object
 * under gravity, advances its animation track and releases any carried object.
 * When the countdown reaches zero it swaps the animator to frame 0x2F, clears
 * the victim and step bytes, and dispatches the next script handler. */
/**
 * Per-tick callback for a script-driven object: plays its periodic sound cue, applies gravity and
 * collision to its work object, advances its animation track and releases any held object. When its
 * countdown expires it resets the animator, clears the victim and step slots, and dispatches the next
 * script handler.
 */
void tickScriptStep(struct ScriptStepObj *self)
{
    u16 clearedValue;
    u8 *sprite;
    u8 *work;
    u8 *animTrack;
    s32 nextCountdown;
    s32 *callbackTable;

    sprite = self->sprite;
    work = self->work;
    animTrack = work + 0x34;
    playSoundPeriodically(0x18C, (u8 *)&self->soundCounter, 0x0F);
    moveEntityWithCollision(work, 0x4000);
    stepAnimationTrack(sprite, animTrack);
    releaseHeldObject((u8 *)self);
    nextCountdown = self->countdown;
    nextCountdown = nextCountdown - 1;
    clearedValue = 0;
    self->countdown = nextCountdown;
    if ((nextCountdown << 16) == 0) {
        setAnimationFrame(sprite, animTrack, 0x2F, 0);
        *(u8 *)(*(u8 **)(work + 0x28) + 1) = clearedValue;
        *((u8 *)self + self->stepIndex * 2 + 0x19) = clearedValue;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep((u8 *)self + 0x18, (u8 *)&self->stepIndex, *callbackTable);
    }
}
