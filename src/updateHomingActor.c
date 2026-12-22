struct S_02025FF0 { u8 pad[0x174C]; u32 camX; u32 camY; };
extern struct S_02025FF0 gMainWorkspace;
u16 getAngleFromDelta(s32, s32);
void advanceMotion(void *, s32);
void setPolarOffset(void *, s32, s32);
s32 getAngleTurnDirection(s32, u16);
void invokeScriptStep(void *, void *, s32);

/* Homing actor step: advance a thrust accumulator, aim at the camera by
 * comparing the current heading to the target angle, turn toward it, compute
 * velocity and apply it; on script step 0x3C reset and dispatch the handler. */
/**
 * Homing actor update: ramps the thrust accumulator up to its cap, aims the actor at the camera, turns
 * the heading toward the target angle, applies the polar velocity and advances motion. When the
 * current script step is 0x3C it clears the step and dispatches the script callback handler.
 */
void updateHomingActor(void *actorObj) {
    u8 *actor = actorObj;
    u8 *workState = *(u8 **)(actor + 0x3C);
    s32 *thrust = (s32 *)(actor + 0x8C);
    s32 oldThrust;
    s32 deltaY;
    s32 deltaX;
    u16 targetAngle;
    s32 turnAmount;
    u8 *stepEntry;
    s32 *callbackTable;

    oldThrust = *thrust;
    if (oldThrust <= 0x17FFF) {
        *thrust = oldThrust + 0x2000;
    }
    deltaY = (s32)gMainWorkspace.camY - *(s32 *)(workState + 0x0C);
    deltaX = (s32)gMainWorkspace.camX - *(s32 *)(workState + 0x08);
    targetAngle = getAngleFromDelta(deltaY, deltaX);
    turnAmount = getAngleTurnDirection(*(s32 *)(actor + 0x7C), targetAngle);
    turnAmount = turnAmount << 8;
    *(s32 *)(actor + 0x7C) = *(s32 *)(actor + 0x7C) + turnAmount;
    setPolarOffset(workState, *(s32 *)(actor + 0x7C), *thrust);
    advanceMotion(workState, 0);
    stepEntry = (u8 *)((s32)*(s16 *)(actor + 0x22) * 2 + (s32)actor);
    if (stepEntry[0x19] == 0x3C) {
        stepEntry[0x19] = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *callbackTable);
    }
}
