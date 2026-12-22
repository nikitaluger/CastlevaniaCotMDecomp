s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 setSpeedTowardPlayer(void *, void *, s32);
s32 checkRoomEntryTransition(void *, s32, void *, s32);
s32 invokeScriptStep(void *, void *, s32);

/**
 * Per-frame update for a fourth player-chasing actor. It steers its speed
 * toward the player using its own pose table (0x080CEF80), advances the pose
 * animation and sprite facing and runs its move command; when the pose counter
 * reaches 3 it forces animation frame 9, clears a script slot byte and
 * dispatches the script callback.
 */
void updateChasingActor4(void *entity) {
    void *self = entity;
    s32 sprite;
    void *motion;
    s32 animState;
    void *pose;
    s32 *callbacks;
    s32 scriptSlot;

    sprite = *(s32 *)((u8 *)self + 0x38);
    motion = *(void **)((u8 *)self + 0x3C);
    animState = (s32)((u8 *)motion + 0x34);
    pose = (void *)((u8 *)motion + 0x48);
    setSpeedTowardPlayer(motion, pose, 0x4000);
    checkRoomEntryTransition(motion, sprite, pose, 0x080CEF80);
    executeMoveCommand(motion, 0x16C1, 0);
    stepAnimationTrack(sprite, animState);
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)motion + 0x10));
    if (*(u8 *)((u8 *)pose + 4) == 3) {
        setObjectAnimationFrame(sprite, animState, 9, 0);
        scriptSlot = *(s16 *)((u8 *)self + 0x22) * 2 + (s32)self;
        *(u8 *)(scriptSlot + 0x19) = 0;
        callbacks = (s32 *)0x08671BB0;
        invokeScriptStep((void *)((u8 *)self + 0x18), (void *)((u8 *)self + 0x22), *callbacks);
    }
}
