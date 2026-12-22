s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, s32);
s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);

/* Run one step of an actor's bytecode script using this area's command table,
 * then refresh its sprite position. If a display/state override claims the
 * frame, switch the actor to its default handler instead. */
/**
 * Runs one step of an actor's bytecode script using this area's command table, then refreshes the
 * sprite's world position. If the actor leaves the camera view it dispatches the overflow handler and
 * returns; if a display-state override claims the frame it switches the actor to its default handler.
 */
void executeActorScriptStep(void *actor)
{
    u8 *actorBytes = actor;
    s32 sprite = *(s32 *)(actorBytes + 0x38);
    s32 target = *(s32 *)(actorBytes + 0x3C);

    if (checkActorViewBounds(sprite, target) == 1) {
        sub_080C31E0(actor, *(void **)(actorBytes + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, target) == 0) {
        int scriptOffset = 0x18;
        s32 scriptIndex;
        s32 scriptIndexOffset;

        *(u32 *)(actorBytes + 0x14) = 0x0866DE40;
        *(u16 *)(actorBytes + 0x22) += 1;
        ((u8 *)(actorBytes + (*(s16 *)(actorBytes + 0x22)) * 2))[0x19]++;
        scriptIndex = *(s16 *)(actorBytes + 0x22);
        scriptIndexOffset = scriptIndex << 1;
        sub_080C31E0(actor, *(void **)(*(u32 *)(actorBytes + 0x14) + *(u8 *)(actorBytes + scriptOffset + scriptIndexOffset) * 4));
        *(u16 *)(actorBytes + 0x22) -= 1;
    }
    syncSpriteToWorldPosition(actor, sprite);
}
