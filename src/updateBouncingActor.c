extern u32 gScriptCallbackTable[];

s32 scaleByRandom(s32);
void stepAnimationTrack(s32, void *);
void advanceMotion(void *, s32);
void setSpriteFacingToTarget(s32, s32);
void invokeScriptStep(void *, void *, s32);

/* Steps the work object's physics and animation and flips the sprite with its
 * depth; when it falls below the bounce height limit it records the bounce
 * point, lowers the limit, sets the part's random timer and runs the next
 * script step. */
/**
 * Steps the work object's physics and animation and flips the sprite with its depth; when it falls
 * below the bounce height limit it records the bounce point, lowers the limit, sets the part's random
 * timer and runs the next script step.
 */
void updateBouncingActor(u8 *actor) {
    u8 *self = actor;
    s32 animHandle = *(s32 *)(self + 0x38);
    u8 *state = *(u8 **)(self + 0x3C);
    u8 *animTrack = state + 0x34;
    u8 *part = 0x48 + state;
    s32 zero;

    advanceMotion(state, 0);
    stepAnimationTrack(animHandle, animTrack);
    setSpriteFacingToTarget(animHandle, *(s32 *)(state + 8));
    {
        s32 posY = *(s32 *)(state + 0xC);
        if (posY < *(s32 *)(self + 0x6C)) {
            s32 frameTimer;
            *(s32 *)(state + 0x48) = posY;
            *(s32 *)(self + 0x6C) = *(s32 *)(self + 0x6C) + (s32)0xFFE00000;
            frameTimer = scaleByRandom(0x3C) + 0x78;
            zero = 0;
            *(u8 *)(part + 4) = frameTimer;
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
            {
                u32 *callbackTable = gScriptCallbackTable;
                invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
            }
        }
    }
}
