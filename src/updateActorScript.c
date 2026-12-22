extern s32 nextRandomWord(void);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void setPartsPeriodicSignalFlag(s32);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/**
 * Per-frame update of an actor driven by its script. Moves the actor's work
 * offset by +1.0 or -1.0 depending on bit 1 of the current script step's flag,
 * occasionally pokes the parts object, and when the actor's trigger byte is
 * set restarts its animation, clears the step flag and dispatches the next
 * script callback.
 */
void updateActorScript(void *actor)
{
    void *sprite = *((void **)((u8 *)actor + 0x38));
    u8 *work = *((u8 **)((u8 *)actor + 0x3C));
    u8 *animState = work + 0x34;
    u8 *parts = work + 0x48;
    s16 scriptIndex = *((s16 *)((u8 *)actor + 0x22));

    if ((((u8 *)actor)[(scriptIndex * 2) + 0x19] & 2) == 0)
    {
        *((s32 *)(work + 0x08)) = (*((s32 *)(work + 0x08))) + 0x10000;
    }
    else
    {
        *((s32 *)(work + 0x08)) = (*((s32 *)(work + 0x08))) + ((s32)0xFFFF0000);
    }
    if ((nextRandomWord() & 0x3F) == 0)
    {
        setPartsPeriodicSignalFlag(*((s32 *)(parts + 0x08)));
    }
    if (((u8 *)actor)[0x4C] != 0)
    {
        setObjectAnimation(sprite, animState, 0, 0);
        scriptIndex = *((s16 *)((u8 *)actor + 0x22));
        ((u8 *)actor)[(scriptIndex * 2) + 0x19] = 0;
        {
            void **callbackSlot = &gScriptCallbackTable;
            invokeScriptStep(((u8 *)actor) + 0x18, ((u8 *)actor) + 0x22, *callbackSlot);
        }
    }
}
