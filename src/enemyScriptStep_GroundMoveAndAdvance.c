s32 updateAnimationMotion(void *, void *, void *, void *);
void initAnimation3FrameData(void *, void *, void *);
void updateSpriteFacingByDistance(void *, void *);
void _call_via_r3(void *, void *, s32, s32);

extern s32 gScriptStepCallbacks[];

/*
 * Enemy script step: runs the ground/motion check and, when the animation
 * action completes, steps X in the facing direction, reinitializes animation
 * frame data, updates facing, clears the current script step byte, and advances
 * the script.
 */
void enemyScriptStep_GroundMoveAndAdvance(void *arg0)
{
    void *anim = *(void **)((u8 *)arg0 + 0x38);
    void *motion = *(void **)((u8 *)arg0 + 0x3C);
    void *animDesc = (u8 *)motion + 0x34;
    void *params = (u8 *)motion + 0x48;

    if (updateAnimationMotion(anim, motion, animDesc, params) != 0) {
        s32 x = *(s32 *)((u8 *)motion + 0x08);
        if (*(u16 *)((u8 *)anim + 0x02) & 0x10) {
            *(s32 *)((u8 *)motion + 0x08) = x + 0x120000;
        } else {
            *(s32 *)((u8 *)motion + 0x08) = x + (s32)0xFFEE0000;
        }
        initAnimation3FrameData(anim, animDesc, params);
        updateSpriteFacingByDistance(anim, motion);
        *(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) = 0;
        {
            s32 *callback = gScriptStepCallbacks;
            _call_via_r3((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, 1, *callback);
        }
    }
}
