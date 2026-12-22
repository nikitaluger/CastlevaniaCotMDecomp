void enableThreeGraphicSlots(void *);
void stepAnimationTrack(void *, void *);
void setObjectAnimationFrame(void *, void *, s32, s32);
void lookupAndCopyPoseAttrs(s32, void *, void *, s32);
void invokeScriptStep(void *, void *, s32);

/**
 * Updates an enemy turn step: refreshes graphic slots, advances animation, and
 * on a turn frame sets facing-dependent horizontal speed, resets the movement
 * timer, and advances the script step before applying movement pose data.
 */
void updateEnemyTurnStep(void *self)
{
    void *sprite = *(void **)((u8 *)self + 0x38);
    void *body = *(void **)((u8 *)self + 0x3C);
    void *animState = (u8 *)body + 0x34;
    void *moveState = (u8 *)body + 0x48;

    enableThreeGraphicSlots((u8 *)body + 0x54);
    stepAnimationTrack(sprite, animState);
    if (*(u8 *)animState & 2) {
        if (*(u16 *)((u8 *)sprite + 2) & 0x10)
            *(s32 *)((u8 *)body + 0x10) = 0x40000;
        else
            *(s32 *)((u8 *)body + 0x10) = (s32)0xFFFC0000;
        setObjectAnimationFrame(sprite, animState, 0xF, 0);
        *(u8 *)((u8 *)moveState + 0x18) = 0;
        *(u8 *)((u8 *)self + (*(s16 *)((u8 *)self + 0x22)) * 2 + 0x19) = 0;
        {
            s32 *scriptCb = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *scriptCb);
        }
    }
    lookupAndCopyPoseAttrs(7, sprite, (u8 *)moveState + 0xC, 0x080CED6E);
}
