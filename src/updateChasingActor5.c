s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 setSpeedTowardPlayer(void *, void *, s32);
s32 checkRoomEntryTransition(void *, s32, void *, s32);
s32 invokeScriptStep(void *, void *, s32);

/**
 * Per-frame update for a fifth player-chasing actor. It steers its speed
 * toward the player using its own pose table (0x080CEFA0), advances the pose
 * animation and sprite facing and runs its move command; when the pose counter
 * reaches 3 it forces animation frame 9, clears a script slot byte and
 * dispatches the script callback.
 */
void updateChasingActor5(void *entity) {
    s32 animState;
    s32 *callbacks;
    s32 sprite;
    void *motion;
    void *pose;

    sprite = *(s32 *)((u8 *)entity + 0x38);
    motion = *(void **)((u8 *)entity + 0x3C);
    animState = motion + 0x34;
    pose = motion + 0x48;
    setSpeedTowardPlayer(motion, pose, 0x4000);
    checkRoomEntryTransition(motion, sprite, pose, 0x080CEFA0);
    executeMoveCommand(motion, 0x16C1, 0);
    stepAnimationTrack(sprite, animState);
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)motion + 0x10));
    if (*(u8 *)((u8 *)pose + 4) == 3) {
        setObjectAnimationFrame(sprite, animState, 9, 0);
        *(s8 *)((s8 *)(*(s16 *)((u8 *)entity + 0x22) * 2 + entity) + 0x19) = 0;
        callbacks = (s32 *)0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + 0x22, *callbacks);
    }
}
