extern void advanceMotion(void *, s32);
extern void stepAnimationTrack(void *, void *);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Falling object update: integrate its motion with no gravity, refresh the
 * animation, and when it finishes (flag 2) switch to animation 7 and run the
 * next script command. */
/**
 * Updates a falling object with no gravity, and when its animation completes switches to animation 7
 * and advances to the next script command.
 */
void updateFallingObjectOnAnimEnd(void *actor)
{
    void *sprite;
    u8 *body;
    u8 *animState;
    s16 scriptIndex;
    u8 *scriptCursor;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(u8 **)((u8 *)actor + 0x3C);
    animState = body + 0x34;

    advanceMotion(body, 0);
    stepAnimationTrack(sprite, animState);

    if (animState[0] & 2) {
        setAnimationFrame(sprite, animState, 7, 1);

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
