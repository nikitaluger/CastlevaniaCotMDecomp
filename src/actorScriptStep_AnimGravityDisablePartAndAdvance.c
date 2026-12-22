void playSoundPeriodically(s32, void *, s32);
void advanceAnimTrack(void *, void *);
void executeMoveCommand(void *, s32, s32);
void disableEffectPartMode(s32);
void invokeScriptStep(void *, void *, s32);

/*
 * Actor script step: plays a periodic sound, advances animation, applies
 * gravity/movement, disables a linked effect part at frame 0x38, then clears
 * the step byte and advances the script at frame 0x3C.
 */
void actorScriptStep_AnimGravityDisablePartAndAdvance(void *arg0)
{
    u8 *self = (u8 *)arg0;
    void *anim = *(void **)(self + 0x38);
    u8 *motion = *(u8 **)(self + 0x3C);
    u8 *animDesc = motion + 0x34;
    u8 *params = motion + 0x48;

    playSoundPeriodically(0x18F, motion + 0x6C, 0x0A);
    advanceAnimTrack(anim, animDesc);
    executeMoveCommand(motion, 0x4000, 0);

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x38)
        disableEffectPartMode(*(s32 *)(params + 0x10));

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x3C)
    {
        s32 *scriptCallback;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        scriptCallback = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptCallback);
    }
}
