s32 advanceAnimTrack(s32, void *);
void executeMoveCommand(void *, s32, s32);
void invokeScriptStep(void *, void *, s32);

// Animator step: set up the animator with its sprite, clear work+0x10 when
// certain sprite flags are set, then look up the current animation frame and
// advance the script step when its frame code is 0x19.
/**
 * Steps an actor's animator: advances its animation track, applies the movement command, and clears
 * the state word at work+0x10 when the sprite's flag bits request it. If the current animation frame's
 * event code is 0x19, it clears the script stack entry and dispatches the script callback, so a frame
 * can trigger a script action.
 */
void stepActorAnimatorScript(void *actor)
{
    void *workState;
    void *animator;
    s32 *callbackTable;
    s32 sprite;
    s32 frameEntry;
    s32 frameIndex;
    s32 frameTableBase;
    s32 *trackTable;

    sprite = *(s32 *)((s8 *)actor + 0x38);
    workState = *(void **)((s8 *)actor + 0x3C);
    animator = (s8 *)workState + 0x34;
    advanceAnimTrack(sprite, animator);
    executeMoveCommand(workState, 0x4000, 0);
    if (0x201 & *(u16 *)((s8 *)workState + 2))
        *(s32 *)((s8 *)workState + 0x10) = 0;
    if (4 & *(u16 *)((s8 *)workState + 2))
        *(s32 *)((s8 *)workState + 0x10) = 0;
    trackTable = *(s32 **)((s8 *)animator + 8);
    frameIndex = *(s16 *)((s8 *)animator + 0xE) + *(u8 *)((s8 *)animator + 1);
    frameTableBase = *trackTable;
    frameEntry = frameIndex * 4 + frameTableBase - 4;
    if (*(u16 *)((s8 *)frameEntry + 2) == 0x19)
    {
        *(s8 *)(((s8 *)(((*(s16 *)((s8 *)actor + 0x22)) * 2) + actor)) + 0x19) = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep((s8 *)actor + 0x18, (s8 *)actor + 0x22, *callbackTable);
    }
}
