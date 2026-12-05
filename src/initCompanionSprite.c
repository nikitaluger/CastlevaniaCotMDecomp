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
struct A_B2494 { u8 p[0x64]; u16 f64; };

/* Set up a companion sprite for this object, initialise its script state and
 * animation, then dispatch the next script step; on failure use the object's
 * default handler. */
/* Initialize companion sprite for actor: allocate sprite/work state, configure handlers/animation, then dispatch next script step. */ void initCompanionSprite(void *actor)
{
    void *spriteObj;
    void *state;
    void *stateData;

    spriteObj = allocSpriteObject();
    if (spriteObj == 0)
        goto fail;

    *(void **)((u8 *)actor + 0x38) = spriteObj;
    allocWorkSlot(actor, 0, 0x48, 0);

    if (*(void **)((u8 *)actor + 0x3C) == 0)
        goto fail;

    *(u32 *)((u8 *)spriteObj + 0x1C) = 0x8000000A;
    state = *(void * volatile *)((u8 *)actor + 0x3C);
    stateData = (u8 *)state + 0x34;
    installUpdateHandler(actor, state, releaseActorEffectSubObject);
    *(u16 *)((u8 *)state + 0x1C) = 0x65;
    *(s16 *)((u8 *)state + 0x22) = findKindIndex();
    if (*(s16 *)((u8 *)state + 0x22) >= 0)
        goto ready;

fail:
    sub_080C31E0(actor, *(void **)((u8 *)actor + 0x24));
    return;

ready:
    *(u16 *)((u8 *)spriteObj + 0x00) |= gMainWorkspace.w;
    setupSpriteGraphics(spriteObj, stateData, 0x98, 2);
    setObjectAnimation(spriteObj, stateData, 0, 0);

    *(u16 *)((u8 *)spriteObj + 0x02) |= 0x0400;
    {
        struct Z { u32 w; u8 b; };
        struct Z zeros = {0, 0};
        ((struct A_B2494 *)actor)->f64 = (u16)zeros.w;
        *(u16 *)((u8 *)actor + 0x02) |= 0x1000;
        *(u8 *)((u8 *)actor + *(s16 *)((u8 *)actor + 0x22) * 2 + 0x19) = zeros.b;
    }

    {
        s32 *handlerPtr = &gScriptCmdCallbackTable;
        u8 *stepTable = (u8 *)actor + 0x18;
        s16 stepIndex;

        startScriptStep(stepTable, (u8 *)actor + 0x22, *handlerPtr);

        stepIndex = *(s16 *)((u8 *)actor + 0x22);
        *(u8 *)((u8 *)actor + stepIndex * 2 + 0x19) += 1;

        stepIndex = *(s16 *)((u8 *)actor + 0x22);
        stepTable += stepIndex * 2;
        sub_080C31E0(actor, *(void **)(*(u8 **)((u8 *)actor + 0x14) + *stepTable * 4));
    }
}
