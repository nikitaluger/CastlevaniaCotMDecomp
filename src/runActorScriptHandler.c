s32 checkActorViewBounds(void *, void *);
void sub_080C31E0(void *, void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);

/* Entity update: leave to the state handler when off-camera or flagged;
 * otherwise, if this frame was not handled by updateObjectDisplayState, dispatch the next
 * script step from the table installed at +0x14 (0x0866DF00 here), then
 * refresh the sprite's screen coordinates. */
/**
 * Per-frame update of a scripted actor: when it is off-camera or its +0x88 flag is set, hand control
 * to the handler at +0x24 and return. Otherwise, if updateObjectDisplayState did not handle the sprite
 * this frame, install action-script table 0x0866DF00, advance the current sub-state's step counter,
 * dispatch the sub-state handler and restore the index; finally sync the sprite to the actor's world
 * position.
 */
void runActorScriptHandler(void *actor) {
    u8 *self = actor;
    void *sprite = *(void **)(self + 0x38);
    void *work = *(void **)(self + 0x3C);
    if (checkActorViewBounds(sprite, work) == 1 || *(u8 *)(self + 0x88) != 0) {
        sub_080C31E0(actor, *(void **)(self + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)(self + 0x14) = 0x0866DF00;
        *(u16 *)(self + 0x22) = (u16)(*(u16 *)(self + 0x22) + 1);
        {
            u8 *step = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            step[0x19] = (u8)(step[0x19] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)(self + 0x22)) * 2;
            u8 *script = self + 0x18;
            u8 subState = *(script + stepOffset);
            void **table = *(void **)(self + 0x14);
            void *handler = table[subState];
            sub_080C31E0(actor, handler);
        }
        *(u16 *)(self + 0x22) = (u16)(*(u16 *)(self + 0x22) - 1);
    }
    syncSpriteToWorldPosition(actor, sprite);
}
