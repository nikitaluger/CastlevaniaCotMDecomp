extern void sub_08005E80(s32);
extern void advanceAnimTrack(void *, void *);
extern void *spawnBudgetedEffect(void *, s32);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Actor script step: when the linked body's animation has flag 0x02 set, spawn
 * two child objects (ids 0x1BC/0x1BD) that inherit a left/right direction,
 * clear the sprite highlight bit, play sound 0x180 and advance the script. */
/**
 * Actor script step: when the linked body's animation has flag 0x02 set, spawns a left/right pair of
 * child objects (ids 0x1BC/0x1BD), clears the sprite highlight bit, plays sound 0x180 and advances the
 * script.
 */
void stepSpawnDirectionalChildren(void *actor)
{
    void *animation;
    u8 *animTrack;
    void *leftChild;
    void *rightChild;
    s32 facing;
    s32 zero;
    u8 *highlight;
    u8 clearedHighlight;
    void **callbackTable;

    animation = *(void **)((u8 *)actor + 0x38);
    animTrack = (u8 *)*(void **)((u8 *)actor + 0x3C) + 0x34;
    advanceAnimTrack(animation, animTrack);

    if (animTrack[0] & 2)
    {
        leftChild = spawnBudgetedEffect(actor, 0x1BC);

        if (*(u16 *)(*(void **)(*(void **)((u8 *)actor + 0x28) + 0x38) + 2) & 0x10)
            facing = 1;
        else
            facing = -1;
        *(s32 *)((u8 *)leftChild + 0x4C) = facing;

        rightChild = spawnBudgetedEffect(actor, 0x1BD);
        *(s32 *)((u8 *)rightChild + 0x4C) = *(s32 *)((u8 *)leftChild + 0x4C);

        highlight = (u8 *)animation + 0x2A;
        clearedHighlight = *highlight & 0xBF;
        zero = 0;
        *highlight = clearedHighlight;

        sub_08005E80(0x180);
        *(s8 *)((u8 *)actor + *(s16 *)((u8 *)actor + 0x22) * 2 + 0x19) = (s8)zero;
        callbackTable = &gScriptCallbackTable;
        invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *callbackTable);
    }
}
