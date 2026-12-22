s32 sub_080A1904(void *, void *, void *);
void updateSpriteFacingByDistance(void *, void *);
void initAnimation3FrameData(void *, void *, void *);
void _call_via_r3(void *, void *, s32, s32);

/*
 * Enemy script step with a long stride: runs the ground/motion check and, when
 * the animation action completes, steps X by 0x26 pixels in the facing
 * direction, reinitializes animation frame data, updates facing, clears the
 * current script step byte, and advances the script.
 */
void enemyScriptStep_LongStrideGroundMoveAndAdvance(void *arg0) {
    void *anim = *(void **)((u8 *)arg0 + 0x38);
    void *motion = *(void **)((u8 *)arg0 + 0x3C);
    void *animDesc = (u8 *)motion + 0x34;
    void *params = (u8 *)motion + 0x48;

    if (sub_080A1904(anim, animDesc, params) != 0) {
        s32 x = *(s32 *)((u8 *)motion + 8);
        if (*(u16 *)((u8 *)anim + 2) & 0x10) {
            *(s32 *)((u8 *)motion + 8) = x + 0x260000;
        } else {
            *(s32 *)((u8 *)motion + 8) = x + 0xFFDA0000;
        }
        initAnimation3FrameData(anim, animDesc, params);
        updateSpriteFacingByDistance(anim, motion);
        *(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) = 0;
        {
            s32 *callback = (s32 *)0x08671BD0;
            _call_via_r3((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, 1, *callback);
        }
    }
}
