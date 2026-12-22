extern u8 gMainWorkspace[];

s32 applyAreaSpecialBehavior(void *, void *, void *);
s32 stepDelayTimer(void *, void *);
void sub_080C31E0(void *, void *);

/* Decide whether to hand an actor back to its default handler: apply any
 * area-specific behavior (which may reposition the sprite), tick the work
 * block's AI script, then check global state for the switch conditions. */
/**
 * Per-frame actor AI update: applies any area-specific behavior, ticks the work block's script delay
 * timer and checks the global switch state, then hands the actor back to its default handler when a
 * switch condition is pending.
 */
void stepActorBehavior(void *actor)
{
    void *actorPtr = actor;
    u8 *position;
    u16 *sprite;
    u8 *workBlock;
    u8 *gameState;

    workBlock = *(u8 **)((u8 *)actorPtr + 0x6C);
    position = workBlock + 4;
    sprite = *(u16 **)((u8 *)actorPtr + 0x38);

    if (applyAreaSpecialBehavior(actorPtr, sprite, position) > 0)
        goto call;

    gameState = gMainWorkspace;
    *sprite = *(u16 *)(gameState + 0x18C2);
    if (stepDelayTimer(workBlock + 0x20, sprite) != 0)
        goto check;

call:
    sub_080C31E0(actorPtr, *(void **)((u8 *)actorPtr + 0x24));
    goto end;

check:
    if (*(u8 *)(gameState + 0x173A) == 0x1C)
        goto call2;
    if (*(u8 *)(gameState + 0x14ED) != 0)
        goto end;
    if (*(u32 *)(gameState + 0x10) == 0)
        goto end;

call2:
    sub_080C31E0(actorPtr, *(void **)((u8 *)actorPtr + 0x24));

end:
    ;
}
