s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, s32);
s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);

/* Run one step of an actor's bytecode script using this area's command table,
 * then refresh its sprite position. If a display/state override claims the
 * frame, switch the actor to its default handler instead. */
/**
 * Runs one step of an actor's bytecode script through the area's command table, then refreshes the
 * sprite position. If the actor leaves the view bounds it runs its pending callback instead, and a
 * display-state override skips the script step.
 */
void runActorScriptAndSyncSprite(void *actor)
{
    u8 *self = actor;
    s32 sprite = *(s32 *)(self + 0x38);
    s32 work = *(s32 *)(self + 0x3C);

    if (checkActorViewBounds(sprite, work) == 1) {
        sub_080C31E0(actor, *(void **)(self + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        int scriptBase = 0x18;
        s32 stepIndex;
        s32 stepOffset;

        *(u32 *)(self + 0x14) = 0x0866FC5C;
        *(u16 *)(self + 0x22) += 1;
        ((u8 *)(self + (*(s16 *)(self + 0x22)) * 2))[0x19]++;
        stepIndex = *(s16 *)(self + 0x22);
        stepOffset = stepIndex << 1;
        sub_080C31E0(actor, *(void **)(*(u32 *)(self + 0x14) + *(u8 *)(self + scriptBase + stepOffset) * 4));
        *(u16 *)(self + 0x22) -= 1;
    }
    syncSpriteToWorldPosition(actor, sprite);
}
