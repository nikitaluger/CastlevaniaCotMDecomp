/* Runs one step of an effect: picks a left/right direction from a target position,
 * stores a speed and its half, then dispatches the routine named by a per-step byte. */
s32 signOf(s32);
void setSpriteFlipForDirection(s32, s32);
void sub_080C31E0(void *, s32);
void invokeScriptStep(void *, void *, s32);

/**
 * Advance one step of a scripted actor: aim its horizontal speed at the target position, mirror the
 * sprite, write the speed and half-speed words, then advance the actor's script step counter and
 * dispatch the new step's handler. The handler is looked up in the actor's per-step function table and
 * called with the actor itself.
 */
void updateActorMotionAndScript(void *self)
{
    s32 sprite = *(s32 *)((u8 *)self + 0x38);
    void *work = *(void **)((u8 *)self + 0x3C);
    void *speedPair = (u8 *)work + 0x48;
    s32 moveSpeed;
    u8 zero;

    if (signOf(*(s32 *)((u8 *)work + 0x08)) > 0) {
        *(s32 *)((u8 *)work + 0x10) = 0x2000;
    } else {
        *(s32 *)((u8 *)work + 0x10) = (s32)0xFFFFE000;
    }
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)work + 0x10));

    moveSpeed = *(s32 *)((u8 *)work + 0x18);
    zero = 0;
    *(u16 *)speedPair = (u16)moveSpeed;
    *(u16 *)((u8 *)speedPair + 2) = (u16)(*(volatile s32 *)((u8 *)work + 0x18) >> 1);

    *(u8 *)((u8 *)self + (*(s16 *)((u8 *)self + 0x22)) * 2 + 0x19) = zero;
    {
        s32 *endFuncs = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *endFuncs);
    }
    {
        u8 *counterPtr = (u8 *)((u32)(*(s16 *)((u8 *)self + 0x22)) * 2 + (u32)self);
        counterPtr[0x19] = (u8)(counterPtr[0x19] + 1);
    }
    {
        s32 stepOffset = (*(s16 *)((u8 *)self + 0x22)) * 2;
        u8 *stepState = (u8 *)self + 0x18;
        u8 command = *(stepState + stepOffset);
        u8 **stepHandlers = *(u8 **)((u8 *)self + 0x14);
        sub_080C31E0(self, (s32)stepHandlers[command]);
    }
}
