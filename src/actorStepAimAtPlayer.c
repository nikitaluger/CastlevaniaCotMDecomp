/*
 * Actor script step: keep the idle animation running, and at step 0x0F aim the
 * actor at the player, clear the step counter and advance the script.
 */
extern s32 getAngleFromDelta(s32 dy, s32 dx);  /* direction angle of a vector */
extern void stepAnimationTrack(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

struct PlayerPos {
    u8 pad[0x174C];
    u32 x;
    u32 y;
};
extern struct PlayerPos gMainWorkspace;

/**
 * Actor script step: keeps the idle animation running and, once the step counter reaches 0x0F, aims
 * the actor at the player's position, resets the counter and advances the script through the callback
 * table.
 */
void actorStepAimAtPlayer(u8 *actor) {
    void *sprite = *(void **)(actor + 0x38);
    u8 *actorData = *(u8 **)(actor + 0x3C);
    u8 *animation = actorData + 0x34;
    u8 *motion = actorData + 0x48;

    stepAnimationTrack(sprite, animation);

    if (*(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) == 0x0F) {
        s32 dy = gMainWorkspace.y - *(s32 *)(actorData + 0x0C);
        s32 dx = gMainWorkspace.x - *(s32 *)(actorData + 0x08);
        *(s32 *)(motion + 4) = getAngleFromDelta(dy, dx);
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        {
            s32 *stepCallback = (s32 *)0x08671BB0;
            invokeScriptStep(actor + 0x18, actor + 0x22, *stepCallback);
        }
    }
}
