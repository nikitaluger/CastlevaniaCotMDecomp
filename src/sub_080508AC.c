extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(void *, s32, s32, s32);
extern void installUpdateHandler(void *, void *, void *);
extern void initWorkStateForKind(void *, void *, void *, void *, s32);
extern void initSpriteGraphics(void *, void *, s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080036C0(s32);
extern s32 signOf(s32);
extern void sub_08051D3C(void *, void *, s32, s32);
extern void sub_08051C58(void *);
extern void sub_08051CA0(void *, void *, void *);
extern void *allocEffectPart(void);
extern void registerScriptObject(void *, s32);
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, u32);
extern void sub_08014290(void);

extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gSpriteAnimDataTable[];
extern u8 D_080CFA98[];
extern u32 gScriptCmdCallbackTable[];
extern struct GfxDef gSpriteKindTable[];

struct Extra {
    u8 mode; u8 kind; u8 layer; u8 priority;
    u16 gfxIndex; u16 anim0; u16 anim1; u16 anim2; u16 anim3; u16 palette;
    u32 object;
};
struct Anim {
    u8 _0[8];
    u32 x; u32 y;
    u8 _10[0x0C];
    s16 kind;
    u8 _1E[0x0A];
    struct Extra *layer;
};
struct GfxDef { u16 gfxIndex; u16 _2; u16 palette; u8 _6[0x0E]; };
struct ObjFlags { u8 pad[2]; u16 flags; };

void sub_080508AC(u8 *self) {
    void *source;
    u8 *sprite;
    struct Anim *work;
    u8 *animator;
    u8 *trail;
    struct Extra *layer;
    s32 zeroByte;
    u8 *kindTable;
    u8 *layerAttrs;
    u8 *camera, *frameCounterPtr, *scrollX, *scrollY;
    u32 scrollIdx;

    source = *(void **)(self + 0xAC);
    sprite = allocSpriteObject();
    if (sprite == NULL) goto fail;
    *(void **)(self + 0x38) = sprite;
    allocWorkSlot(self, 0, 0x140, 0);
    if (*(u32 *)(self + 0x3C) == 0) goto fail;
    *(u32 *)(sprite + 0x1C) = 1;
    work = *(struct Anim **)(self + 0x3C);
    animator = (u8 *)work + 0x34;
    trail = (u8 *)work + 0x48;
    installUpdateHandler(self, (u8 *)work, (void *)sub_08014290);
    initWorkStateForKind(self, sprite, (u8 *)work, source, 39);
    initSpriteGraphics(sprite, animator, (s32)gSpriteAnimDataTable + *(s16 *)((u8 *)work + 0x1C) * 0xC);
    setAnimationFrame(sprite, animator, 0, 0);
    sub_080036C0(10);
    if (signOf(work->x) > 0) {
        *(u8 *)(self + 0x6C) = 1;
        ((struct ObjFlags *)sprite)->flags |= 0x10;
    } else {
        *(u8 *)(self + 0x6C) = 0xFF;
        *(u16 *)(sprite + 2) &= 0xFFEF;
    }
    *(u32 *)(trail + 0x58) = work->x;
    *(u32 *)(trail + 0x5C) = work->y;
    *(u32 *)(trail + 0xA8) = work->x;
    *(u32 *)(trail + 0xAC) = work->y;
    sub_08051D3C(self, trail + 0x58, 0, 1);
    sub_08051C58(self);
    sub_08051CA0(self, (u8 *)work, trail);
    layerAttrs = D_080CFA98;
    work->layer = allocEffectPart();
    layer = work->layer;
    if (layer == NULL) goto fail;
    goto body;

fail:
    sub_080C31E0(self, *(void **)(self + 0x24));
    return;

body:
    layer->kind = 5;
    work->layer->layer = 8;
    work->layer->priority = 1;
    {
        layer = work->layer;
        zeroByte = 0;
        kindTable = (u8 *)gSpriteKindTable;
        layerAttrs = D_080CFA98;
        work->layer->gfxIndex = *(u16 *)(kindTable + *(s16 *)((u8 *)work + 0x1C) * 20);
        work->layer->anim0 = *(u16 *)(layerAttrs + 0);
        work->layer->anim1 = *(u16 *)(layerAttrs + 2);
        work->layer->anim2 = *(u16 *)(layerAttrs + 4);
        work->layer->anim3 = *(u16 *)(layerAttrs + 6);
        work->layer->palette = *(u16 *)(kindTable + *(s16 *)((u8 *)work + 0x1C) * 20 + 4);
        work->layer->object = (u32)sprite;
    }
    camera = gCameraState;
    frameCounterPtr = gMainWorkspace;
    frameCounterPtr += 0x18A8;
    scrollIdx = ((u32)*frameCounterPtr + 1) * 0x40;
    scrollX = camera + 0x1278;
    *(u32 *)(sprite + 0x14) = work->x - ((*(u32 *)(scrollX + scrollIdx) + 0x8000) & 0xFFFF0000);
    scrollIdx = ((u32)*frameCounterPtr + 1) * 0x40;
    scrollY = camera + 0x127C;
    *(u32 *)(sprite + 0x18) = work->y - ((*(u32 *)(scrollY + scrollIdx) + 0xFFFF8000) & 0xFFFF0000);
    registerScriptObject(self, 0);
    {
        u16 flags = *(u16 *)(self + 2);
        flags |= 0x1000;
        *(u16 *)(self + 2) = flags;
    }
    *(u8 *)((u32)(*(s16 *)(self + 0x22) * 2) + (u32)self + 0x19) = (u8)zeroByte;
    {
        u32 *scriptOps = (u32 *)gScriptCmdCallbackTable;
        u8 *scriptSlots = self + 0x18;
        startScriptStep(scriptSlots, self + 0x22, *scriptOps);
        {
            u8 *stepTimePtr = (u8 *)((u32)(*(s16 *)(self + 0x22) * 2) + (u32)self + 0x19);
            *stepTimePtr = (u8)(*stepTimePtr + 1);
            stepTimePtr = scriptSlots;
            stepTimePtr += *(s16 *)(self + 0x22) * 2;
            {
                u8 opcode = *stepTimePtr;
                void *nextHandler = ((void **)*(void **)(self + 0x14))[opcode];
                sub_080C31E0(self, nextHandler);
            }
        }
    }
}
