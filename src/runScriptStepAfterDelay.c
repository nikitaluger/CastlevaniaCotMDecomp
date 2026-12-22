extern void setAnimationFrame(void *, void *, s32, s32);
extern void stepAnimationTrack(void *, void *);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Idle update for a scripted object: refresh its animation and, after a
 * 32-frame delay, play animation 5 and execute the next script command. */
/**
 * Updates a scripted object while idle, and after a 32-frame delay plays animation 5 and advances to
 * the next script command.
 */
void runScriptStepAfterDelay(void *actor)
{
    void *sprite;
    u8 *body;
    u8 *timerBase;
    u8 *animState;
    s16 scriptIndex;
    u8 *scriptCursor;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(u8 **)((u8 *)actor + 0x3C);
    animState = body + 0x34;
    timerBase = body + 0x48;

    stepAnimationTrack(sprite, animState);

    if ((timerBase[0x0C] = timerBase[0x0C] + 1) == 0x20) {
        setAnimationFrame(sprite, animState, 5, 0);

        scriptIndex = *(s16 *)((u8 *)actor + 0x22);
        ((u8 *)actor)[scriptIndex * 2 + 0x19] = 0;

        {
            void **scriptTable = &gScriptCallbackTable;
            scriptCursor = (u8 *)actor + 0x18;
            invokeScriptStep(scriptCursor, (u8 *)actor + 0x22, *scriptTable);
        }

        scriptIndex = *(s16 *)((u8 *)actor + 0x22);
        ((u8 *)actor)[scriptIndex * 2 + 0x19]++;

        scriptIndex = *(s16 *)((u8 *)actor + 0x22);
        scriptCursor = scriptCursor + scriptIndex * 2;
        sub_080C31E0(actor, *(void **)(*(u32 *)((u8 *)actor + 0x14) + scriptCursor[0] * 4));
    }
}
