s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 setSpeedTowardPlayer(void *, void *, s32);
s32 checkRoomEntryTransition(void *, s32, void *, s32);
s32 invokeScriptStep(void *, void *, s32);

/* Entity update: derive a facing-dependent displacement and pose (using the
 * table at 0x080CF070), advance the physics step and apply the animation to
 * the sprite; when the pose counter reaches 2, force animation 9 and clear the
 * script-phase byte. */
/**
 * Updates an actor's facing speed, movement, and animation for the current pose step, then sets
 * animation 9 and advances the script when the pose phase reaches 2.
 */
void updateActorPoseMovementToPhase2(void *actor) {
    s32 animTrack;
    s32 sprite;
    s32 *scriptCallbacks;
    void *body;
    void *poseState;

    sprite = *(s32 *)((u8 *)actor + 0x38);
    body = *(void **)((u8 *)actor + 0x3C);
    animTrack = body + 0x34;
    poseState = body + 0x48;
    setSpeedTowardPlayer(body, poseState, 0x3000);
    checkRoomEntryTransition(body, sprite, poseState, 0x080CF070);
    executeMoveCommand(body, 0x16C1, 0);
    stepAnimationTrack(sprite, animTrack);
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)body + 0x10));
    if (*(u8 *)((u8 *)poseState + 4) == 2) {
        setObjectAnimationFrame(sprite, animTrack, 9, 0);
        *(s8 *)((s8 *)(*(s16 *)((u8 *)actor + 0x22) * 2 + actor) + 0x19) = 0;
        scriptCallbacks = (s32 *)0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *scriptCallbacks);
    }
}
