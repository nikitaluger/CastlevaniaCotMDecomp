extern s32 getAngleFromDelta(s32, s32);
extern s32 getAngleTurnDirection(s32, s32);
extern void stepTravellingObject(void *);
extern void invokeScriptStep(void *, void *, s32);

struct S_02025FF0_1750 { u8 _0[0x174C]; s32 f174C; s32 f1750; };
extern struct S_02025FF0_1750 gMainWorkspace;

/* Steers an object toward the player by a one-step angle change, advances its
 * animation timer, and triggers the stored effect on frame 0xF0. */
/**
 * Steers an object toward a target point: it computes the angle to the target, turns the object's
 * heading by one step (turnStep << 8), then advances its travelling motion. When the current animation
 * frame is 0xF0 it clears the frame marker and dispatches the actor's next script step.
 */
void steerTowardTarget(void *obj) {
    u8 *self = (u8 *)obj;
    u8 *target = *(u8 **)(self + 0x3C);
    s32 heading = *(s32 *)(self + 0x7C);
    s32 deltaX = gMainWorkspace.f1750 - *(s32 *)(target + 0x0C);
    s32 deltaY = gMainWorkspace.f174C - *(s32 *)(target + 0x08);
    s32 targetAngle = getAngleFromDelta(deltaX, deltaY);
    s32 turnStep = getAngleTurnDirection(heading, targetAngle);

    *(s32 *)(self + 0x7C) = *(s32 *)(self + 0x7C) + (turnStep << 8);
    stepTravellingObject(obj);

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0xF0) {
        s32 *lit;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        lit = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *lit);
    }
}
