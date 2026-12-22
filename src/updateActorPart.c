void stepAnimationTrack(s32, s32);
void executeMoveCommand(void *, s32, s32);
s32 checkActorViewBounds(s32, s32);
void checkRoomEntryTransition(void *, s32, void *, s32);
void invokeScriptStep(void *, void *, s32);

/* Per-frame update of one object part: bail out when the target is off-screen,
 * otherwise run its motion update, apply its current animation frame, and once
 * the animation reaches phase 3 advance the object's remaining part script. */
/**
 * Per-frame update of one actor part. Culls it when the target leaves the camera view, otherwise runs
 * the room-transition check, the movement command, and the animation step, then advances the part's
 * script once the animation reaches phase 3.
 */
void updateActorPart(void *actor) {
    u8 *actorBytes = actor;
    u8 *gfx = *(u8 **)(actorBytes + 0x38);
    u8 *target = *(u8 **)(actorBytes + 0x3C);
    u8 *spriteData = target + 0x34;
    u8 *animState = target + 0x48;
    if (checkActorViewBounds((s32)gfx, (s32)target) == 1) return;
    checkRoomEntryTransition(target, (s32)gfx, animState, 0x080CEBD8);
    executeMoveCommand(target, 0x16C1, 0);
    stepAnimationTrack((s32)gfx, (s32)spriteData);
    if (*(u8 *)(animState + 4) == 3) {
        void **callbackTable;
        *(u8 *)(actorBytes + *(s16 *)(actorBytes + 0x22) * 2 + 0x19) = 0;
        callbackTable = (void **)0x08671BB0;
        invokeScriptStep(actorBytes + 0x18, actorBytes + 0x22, *callbackTable);
    }
}
