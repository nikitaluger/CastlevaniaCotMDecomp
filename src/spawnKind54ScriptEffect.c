struct GlobalState { u8 _0[0x18C2]; u16 gfxFlags; };
extern struct GlobalState gMainWorkspace;
struct SubObject { u8 _0, f1, f2, f3; u16 f4, f6, f8, fA, fC, fE; u32 f10; };
struct HostObject {
    u8 _0[8]; u32 f8, fC; u8 _10[0xC]; s16 f1C; u8 _1E[4]; s16 f22; u8 _24[4];
    struct SubObject *f28; u8 _2C[0x1C]; u32 f48;
};
struct SpawnParams { u8 _0[0x10]; u16 f10; u16 f12; u8 _14[0x14]; };
extern struct SpawnParams gEffectGfxTable[];
extern u8 gKind54VariantTable[];
extern u32 gKind54SpawnPosTable[];
extern s16 gKind54FrameTable[];
extern u8 D_08101A84[];
extern u32 gScriptCmdCallbackTable;
extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern void installUpdateHandler(void *, void *, void *);
extern void initSpriteGraphics(void *, void *, s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void *allocEffectPart(void);
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);
extern void updateActorEffectSubObject(void);

void spawnKind54ScriptEffect(u8 *actor) {
    s32 sprite;
    struct HostObject *work;
    u8 *animTrack;
    u16 *layerAttrs;
    u8 *scriptStream;
    u32 *timerCallbacks;
    u8 *scriptStep;
    u8 zero;
    u8 one;

    sprite = (s32)allocSpriteObject();
    if (sprite == 0) goto fail;
    *(u32 *)(actor + 0x38) = sprite;
    allocWorkSlot(actor, 0, 0x48, 0);
    if (*(u32 *)(actor + 0x3C) == 0) goto fail;
    *(u32 *)(sprite + 0x1C) = 0x80000009;
    work = (struct HostObject *)*(u8 **)(actor + 0x3C);
    animTrack = (u8 *)work + 0x34;
    installUpdateHandler(actor, (u8 *)work, updateActorEffectSubObject);
    zero = 0;
    work->f1C = 0x54;
    {
        u8 v = gKind54VariantTable[*(u8 *)(actor + 0x4C)];
        *(u8 *)(actor + 0x50) = v;
    }
    work->f8 = gKind54SpawnPosTable[*(u8 *)(actor + 0x4C)];
    work->fC = 0xFFE00000;
    *(u8 *)(actor + 0x58) = (one = 1);
    *(u16 *)sprite = gMainWorkspace.gfxFlags;
    initSpriteGraphics((void *)sprite, animTrack, (s32)0x08101A78);
    setAnimationFrame((void *)sprite, animTrack, gKind54FrameTable[*(u8 *)(actor + 0x50)], 1);
    layerAttrs = (u16 *)((u8 *)D_08101A84 + 8 * *(u8 *)(actor + 0x50));
    work->f28 = (struct SubObject *)allocEffectPart();
    if (work->f28 == NULL) goto fail;
    goto ok;
fail:
    sub_080C31E0(actor, *(void **)(actor + 0x24));
    return;
ok:
    work->f28->f1 = zero;
    work->f28->f2 = 8;
    work->f28->f3 = one;
    work->f28->f4 = gEffectGfxTable[work->f1C].f10;
    work->f28->f6 = layerAttrs[0];
    work->f28->f8 = layerAttrs[1];
    work->f28->fA = layerAttrs[2];
    work->f28->fC = layerAttrs[3];
    work->f28->fE = gEffectGfxTable[work->f1C].f12;
    work->f28->f10 = sprite;
    *(u16 *)(actor + 2) |= 0x1000;
    *(u8 *)(actor + (u32)*(s16 *)(actor + 0x22) * 2 + 0x19) = zero;
    timerCallbacks = &gScriptCmdCallbackTable;
    scriptStream = actor + 0x18;
    startScriptStep(scriptStream, actor + 0x22, (s32)*timerCallbacks);
    *(u8 *)(actor + (u32)*(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
    scriptStep = scriptStream + (u32)*(s16 *)(actor + 0x22) * 2;
    sub_080C31E0(actor, *(void **)(*(u8 **)(actor + 0x14) + *(u8 *)scriptStep * 4));
}
