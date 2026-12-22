s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 setSpeedTowardPlayer(void *, void *, s32);
s32 checkRoomEntryTransition(void *, s32, void *, s32);
void invokeScriptStep(void *, void *, s32);

/* Entity update: derive a facing-dependent displacement and pose (table at
 * 0x080CEDFC), advance the physics step and animation, then apply the pose;
 * when the pose counter reaches 3, clear the script-phase byte and fire the
 * callback at 0x08671BB0. */
/**
 * Updates an actor's pose-driven movement and animation, then advances the script when the pose
 * counter reaches 3.
 */
void updateActorPoseMovementNoFrame(void *actor) {
    s32 sprite = *(s32 *)((u8 *)actor + 0x38);
    void *body = *(void **)((u8 *)actor + 0x3C);
    void *animState = (u8 *)body + 0x34;
    void *poseState = (u8 *)body + 0x48;
    setSpeedTowardPlayer(body, poseState, 0x4000);
    checkRoomEntryTransition(body, sprite, poseState, 0x080CEDFC);
    executeMoveCommand(body, 0x16C1, 0);
    stepAnimationTrack(sprite, (s32)animState);
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)body + 0x10));
    if (*(u8 *)((u8 *)poseState + 4) == 3) {
        *((s8 *)(((s16 *)((u8 *)actor + 0x22))[0] * 2 + (u8 *)actor + 0x19)) = 0;
        {
            s32 *scriptCallback = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *scriptCallback);
        }
    }
}
