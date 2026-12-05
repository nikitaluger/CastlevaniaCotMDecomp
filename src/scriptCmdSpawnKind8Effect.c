#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
/* Sprite built by the scripted effect spawners: OAM words at 0x00/0x02,
 * camera-relative world X/Y at 0x14/0x18, graphics/type id at 0x1C. */
struct SpawnSprite { u16 flags0; u8 pad2[0x12]; u32 worldX, worldY, typeId; u8 pad20[0x60]; };
/* Work block at the script object's +0x3C: effect kind at 0x04, motion deltas
 * at 0x08/0x0C, graphics config index at 0x12, animation data at 0x34. */
struct SpawnLogic { u8 pad0[4]; u16 kind; u8 pad6[2]; u32 moveX, moveY; u8 pad10[0xC]; s16 cfgIndex; u8 pad1E[0x16]; u8 pad34[0x14]; };
extern struct SpawnSprite *allocSpriteObject(void);
extern void allocWorkSlot(void *arg0, int a, int b, int c);
extern void installUpdateHandler(void *a, struct SpawnLogic *b, void (*c)(void));
extern void updateScriptedEffectObject(void);
extern void initWorkStateForKind(void *a, struct SpawnSprite *b, struct SpawnLogic *c, u32 d, u32 e);
extern void initSpriteGraphics(struct SpawnSprite *a, u8 *b, void *c);
extern void setAnimationFrame(struct SpawnSprite *a, u8 *b, int c, int d);
extern void allocSpriteConfigPart(void *a, struct SpawnLogic *b, struct SpawnSprite *c);
extern void *spawnBudgetedEffect(void *a, int b);
extern void _call_via_r1(void *a, u32 b);
extern void startScriptStep(u8 *a, s16 *b, u32 c);
extern void registerScriptObject(void *a, u32 b);
extern u8 gCameraState[]; extern u8 gMainWorkspace[]; extern u8 gSpriteAnimDataTable[]; extern u32 gScriptCmdCallbackTable;

/* Spawn a scripted sprite plus a budgeted child effect of kind 8: set up the
 * work block, config part and kind from the owner's byte, place the sprite
 * against the camera scroll, then advance to the first script step handler. */
void scriptCmdSpawnKind8Effect(void *scriptObj) {
    struct SpawnSprite *sprite;
    struct SpawnLogic *logic;
    u32 spawnParam;
    s32 zero;
    u8 *animData;
    void *childEffect;
    u8 *coordTable, *scrollState, *xBase, *yBase;
    u32 scrollOffset;
    u8 *scriptState;
    u32 *timerCallbackSlot;

    spawnParam = U32(scriptObj, 0xAC);
    sprite = allocSpriteObject();
    if (sprite == 0) {
        _call_via_r1(scriptObj, U32(scriptObj, 0x24));
        return;
    }
    U32(scriptObj, 0x38) = (u32)sprite;
    allocWorkSlot(scriptObj, 0, 0x58, 0);
    if (U32(scriptObj, 0x3C) == 0) {
        _call_via_r1(scriptObj, U32(scriptObj, 0x24));
        return;
    }
    sprite->typeId = 0x8000000A;
    logic = (struct SpawnLogic *)U32(scriptObj, 0x3C);
    animData = (u8 *)logic + 0x34;
    installUpdateHandler(scriptObj, logic, updateScriptedEffectObject);
    {
        extern s16 gKind8EffectKindTable[]; /* per-variant kind ids, indexed by the owner byte */
        s16 *kindTable = gKind8EffectKindTable;
        initWorkStateForKind(scriptObj, sprite, logic, spawnParam, kindTable[U8(scriptObj, 0x4C) * 2]);
    }
    do { zero = 0; } while (0);
    logic->kind = 8;
    initSpriteGraphics(sprite, animData, (u8 *)gSpriteAnimDataTable + logic->cfgIndex * 12);
    setAnimationFrame(sprite, animData, 0, 1);
    allocSpriteConfigPart(scriptObj, logic, sprite);
    childEffect = spawnBudgetedEffect(scriptObj, 0xF0);
    if (childEffect == 0) {
        _call_via_r1(scriptObj, U32(scriptObj, 0x24));
        return;
    }
    {
        u8 copiedByte = U8(scriptObj, 0x4C);
        U8(childEffect, 0x4C) = copiedByte;
    }
    U8(childEffect, 0x7C) = zero;
    coordTable = gCameraState;
    scrollState = gMainWorkspace;
    scrollState += 0x18A8;
    scrollOffset = ((u32)*scrollState + 1) * 0x40;
    xBase = coordTable + 0x1278;
    sprite->worldX = logic->moveX - ((*(u32 *)(xBase + scrollOffset) + 0x8000) & 0xFFFF0000);
    scrollOffset = ((u32)*scrollState + 1) * 0x40;
    yBase = coordTable + 0x127C;
    sprite->worldY = logic->moveY - ((*(u32 *)(yBase + scrollOffset) + 0xFFFF8000) & 0xFFFF0000);
    registerScriptObject(scriptObj, 0);
    U16(scriptObj, 0x02) = 0x1000 | U16(scriptObj, 0x02);
    U8(scriptObj, 0x19 + (s16)U16(scriptObj, 0x22) * 2) = zero;
    timerCallbackSlot = &gScriptCmdCallbackTable;
    scriptState = (u8 *)scriptObj + 0x18;
    startScriptStep(scriptState, (s16 *)((u8 *)scriptObj + 0x22), *timerCallbackSlot);
    {
        u8 *stepSlot;
        stepSlot = (u8 *)((s16)U16(scriptObj, 0x22) * 2 + (u32)scriptObj);
        stepSlot[0x19] = (u8)(stepSlot[0x19] + 1);
        {
            u8 *scriptEntry;
            scriptEntry = scriptState + (s16)U16(scriptObj, 0x22) * 2;
            _call_via_r1(scriptObj, *(u32 *)(U32(scriptObj, 0x14) + *scriptEntry * 4));
        }
    }
}
