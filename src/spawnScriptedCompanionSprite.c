extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern void installUpdateHandler(void *, void *, void *);
extern s16 findKindIndex(void);
extern void setupSpriteGraphics(void *, void *, s32, s32);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);
extern void releaseActorEffectSubObject(void);
extern s32 gScriptCmdCallbackTable;

struct S_02025FF0 {
    u8 _0x000[0x18C2];
    u16 w;
};
extern struct S_02025FF0 gMainWorkspace;

/* Set up a companion sprite for this object, initialise its script state, then
 * dispatch the next script step; on failure use the object's default handler. */
/* Spawn the companion sprite for `obj`, initialise its script state, then dispatch the first script step's handler; if sprite or work-slot allocation fails, run the object's current handler instead. */ void spawnScriptedCompanionSprite(void *obj)
{
    void *sprite;
    void *scriptState;
    void *stateArg;

    sprite = allocSpriteObject();
    if (sprite == 0)
        goto fallback;

    *(void **)((u8 *)obj + 0x38) = sprite;
    allocWorkSlot(obj, 0, 0x48, 0);

    if (*(void **)((u8 *)obj + 0x3C) == 0)
        goto fallback;

    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000009;
    scriptState = *(void * volatile *)((u8 *)obj + 0x3C);
    stateArg = (u8 *)scriptState + 0x34;
    installUpdateHandler(obj, scriptState, releaseActorEffectSubObject);
    *(u16 *)((u8 *)scriptState + 0x1C) = 0x65;
    *(s16 *)((u8 *)scriptState + 0x22) = findKindIndex();
    if (*(s16 *)((u8 *)scriptState + 0x22) >= 0)
        goto ready;

fallback:
    sub_080C31E0(obj, *(void **)((u8 *)obj + 0x24));
    return;

ready:
    *(u16 *)((u8 *)sprite + 0x00) |= gMainWorkspace.w;
    setupSpriteGraphics(sprite, stateArg, 0x90, 2);
    setObjectAnimation(sprite, stateArg, 0x10, 0);

    *(u16 *)((u8 *)sprite + 0x02) |= 0x0400;
    *(u16 *)((u8 *)obj + 0x02) |= 0x1000;

    *(u8 *)((u8 *)obj + *(s16 *)((u8 *)obj + 0x22) * 2 + 0x19) = 0;

    {
        s32 *scriptCmdTable = &gScriptCmdCallbackTable;
        u8 *stepCursor = (u8 *)obj + 0x18;
        s16 stepIndex;

        startScriptStep(stepCursor, (u8 *)obj + 0x22, *scriptCmdTable);

        stepIndex = *(s16 *)((u8 *)obj + 0x22);
        *(u8 *)((u8 *)obj + stepIndex * 2 + 0x19) += 1;

        stepIndex = *(s16 *)((u8 *)obj + 0x22);
        stepCursor += stepIndex * 2;
        sub_080C31E0(obj, *(void **)(*(u8 **)((u8 *)obj + 0x14) + *stepCursor * 4));
    }
}
