s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 setSpeedTowardPlayer(void *, void *, s32);
s32 checkRoomEntryTransition(void *, s32, void *, s32);
s32 invokeScriptStep(void *, void *, s32);

/* Entity update: derive a facing-dependent displacement and pose (using the
 * table at 0x080CF04C), advance the physics step and apply the animation to
 * the sprite; when the pose counter reaches 3, force animation 9 and clear the
 * script-phase byte. */
/**
 * Updates an actor's facing speed, movement, and animation for the current pose step, then sets
 * animation 9 and advances the script when the pose phase reaches 3.
 */
void updateActorPoseMovement(void *entity) {
    s32 animTrack;
    void *body;
    s32 sprite;
    s32 *scriptCallbacks;
    void *poseState;

    sprite = *(s32 *)((u8 *)entity + 0x38);
    body = *(void **)((u8 *)entity + 0x3C);
    animTrack = body + 0x34;
    poseState = body + 0x48;
    setSpeedTowardPlayer(body, poseState, 0x4000);
    checkRoomEntryTransition(body, sprite, poseState, 0x080CF04C);
    executeMoveCommand(body, 0x16C1, 0);
    stepAnimationTrack(sprite, animTrack);
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)body + 0x10));
    if (*(u8 *)((u8 *)poseState + 4) == 3) {
        setObjectAnimationFrame(sprite, animTrack, 9, 0);
        *(s8 *)((s8 *)(*(s16 *)((u8 *)entity + 0x22) * 2 + entity) + 0x19) = 0;
        scriptCallbacks = (s32 *)0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + 0x22, *scriptCallbacks);
    }
}
