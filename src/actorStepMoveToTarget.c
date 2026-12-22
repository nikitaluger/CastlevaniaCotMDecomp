/*
 * Actor script step: play animation frame 0 and move the body toward its
 * target point. Within one unit of the target, clear the step counter and run
 * the next script step; otherwise steer toward the target and update the
 * sprite's facing flag from the movement angle.
 */
extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 isPointWithinRange(void *, s32, s32, s32, s32);
extern void sub_08014B1C(void *, void *, s32, s32);
extern void setSpriteFlip(void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern s32 gScriptStepCallbacks;

/**
 * Actor script step that plays the walk animation and moves the actor toward the step's target point.
 * When the actor is within one unit of the target it clears the step counter and runs the next script
 * step through the callback table; otherwise it steers toward the target and updates the sprite's
 * facing flag from the motion angle.
 */
void actorStepMoveToTarget(void *actor)
{
    u8 *self = (u8 *)actor;
    void *sprite = *(void **)(self + 0x38);
    u8 *actorData = *(u8 **)(self + 0x3C);
    u8 *animation;
    u8 *motion;

    animation = actorData + 0x34;
    motion = actorData + 0x48;  /* move record: target X/Y at +8/+0xC, angle at +0x20 */
    setAnimationFrame(sprite, animation, 0, 1);
    if (isPointWithinRange(actorData, *(s32 *)(motion + 8), *(s32 *)(motion + 0x0C), 0x80000, 0x80000) == 1) {
        s32 *stepCallback;
        *(s8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = 0;
        stepCallback = &gScriptStepCallbacks;
        sub_080C31E8(self + 0x18, self + 0x22, 1, *stepCallback);
        return;
    }
    sub_08014B1C(actorData, actorData + 0x64, *(s32 *)(motion + 8), *(s32 *)(motion + 0x0C));
    setSpriteFlip(sprite, *(s32 *)(motion + 0x20));
}
