extern u8 gMainWorkspace[];

s32 applyAreaSpecialBehavior(void *, void *, void *);
s32 stepDelayTimer(void *, void *);
void sub_080C31E0(void *, void *);

/* Decide whether to hand an actor back to its default handler: apply any
 * area-specific behavior (which may reposition the sprite), tick the work
 * block's AI script, then check global state for the switch conditions. */
/**
 * Per-actor update handler for special area modes. It applies the area's special behavior to the
 * actor's sprite and work position; when that does nothing it clears the actor's special timer,
 * refreshes the sprite from the global state, and steps the work block's delay timer. Depending on the
 * current game mode and flags it then hands the actor back to its default handler.
 */
void updateActorSpecialMode(void *actor)
{
    void *self = actor;
    u8 *workPos;
    u16 *sprite;
    u8 *workBlock;
    u8 *gameState;

    workBlock = *(u8 **)((u8 *)self + 0x6C);
    workPos = workBlock + 4;
    sprite = *(u16 **)((u8 *)self + 0x38);

    if (applyAreaSpecialBehavior(self, sprite, workPos) > 0)
        goto call;

    *(u16 *)(*(u8 **)(workPos + 0x2C) + 0x14) = 0;
    gameState = gMainWorkspace;
    *sprite = *(u16 *)(gameState + 0x18C2);
    if (stepDelayTimer(workBlock + 0x20, sprite) != 0)
        goto check;

call:
    sub_080C31E0(self, *(void **)((u8 *)self + 0x24));
    goto end;

check:
    if (*(u8 *)(gameState + 0x173A) == 0x1C)
        goto call2;
    if (*(u8 *)(gameState + 0x14ED) != 0)
        goto end;
    if (*(u32 *)(gameState + 0x10) == 0)
        goto end;

call2:
    sub_080C31E0(self, *(void **)((u8 *)self + 0x24));

end:
    ;
}
