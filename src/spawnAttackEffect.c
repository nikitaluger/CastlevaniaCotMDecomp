extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern void *allocEffectPart(void);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void setAnimationFrame(u8 *, u8 *, s32, s32);
extern s32 getAttackEffectIndex(void);
extern void sub_080915F4(void);
extern void sub_080C31E0(u8 *, s32);
extern s32 startScriptStep(u8 *, u8 *, s32);
extern u32 gScriptCmdCallbackTable[];
extern u8 gAttackEffectAnimTable[];
extern u8 gAttackEffectFrameTable[];

struct AnimLayer {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u32 object;
    u16 f14;
};
struct EffectWork {
    u32 status;
    u32 worldX;
    u32 worldY;
    s32 savedHandler;
    struct AnimLayer *layer;
    u8 anim[4];
};
struct AttackSource { u8 pad[4]; s16 *coords; };
struct MainWorkspace { u8 pad[0x18A8]; u8 scrollIndex; u8 pad2[0x19]; u16 gfxFlags; };
struct ScrollState { u8 pad[0x1278]; u32 scrollX; u32 scrollY; };
extern struct MainWorkspace gMainWorkspace;
extern struct ScrollState gCameraState;

/* Spawn an attack effect sprite at the attack source's map position, set up its animation and update handler, then advance the script. */ void spawnAttackEffect(u8 *object) {
    u8 *sprite;
    struct EffectWork *work;
    u8 *anim;
    u8 *spriteLayer;
    s32 status;
    u32 zero;
    u32 four;
    u8 *camera;
    u32 scrollOffset;
    struct AttackSource *source;
    s16 *coords;
    u32 *callbackSlot;
    u8 *commandPtr;

    source = *(struct AttackSource **)(object + 0xac);
    sprite = allocSpriteObject();
    if ((sprite == 0) ||
        (*(u8 **)(object + 0x38) = sprite,
         allocWorkSlot(object, 0, 0x28, 0),
         work = *(struct EffectWork **)(object + 0x3c),
         work == 0) ||
        (anim = (u8 *)work + 0x14,
         work->savedHandler = *(s32 *)(object + 0x24),
         *(u32 *)(object + 0x24) = (u32)sub_080915F4,
         coords = source->coords,
         work->worldX = (u32)(coords[0] << 16),
         work->worldY = (u32)(coords[1] << 16),
         spriteLayer = allocEffectPart(),
         work->layer = (struct AnimLayer *)spriteLayer,
         spriteLayer == 0) ||
        (zero = 0,
         four = 4,
         work->layer->f1 = four,
         work->layer->f2 = 8,
         work->layer->f3 = zero,
         work->layer->f4 = zero,
         work->layer->f6 = four,
         work->layer->f8 = 6,
         work->layer->fa = zero,
         work->layer->fc = 0xfff9,
         work->layer->fe = zero,
         work->layer->object = (u32)sprite,
         work->layer->f14 = zero,
         *(u16 *)sprite |= gMainWorkspace.gfxFlags,
         *(u32 *)(sprite + 0x1c) = 0x8000000e,
         camera = (u8 *)&gCameraState,
         scrollOffset = 0x1278,
         *(u32 *)(sprite + 0x14) = work->worldX - ((*(u32 *)(camera + scrollOffset + ((gMainWorkspace.scrollIndex + 1) << 6)) + 0x8000) & 0xffff0000),
         scrollOffset = 0x127c,
         *(u32 *)(sprite + 0x18) = work->worldY - ((*(u32 *)(camera + scrollOffset + ((gMainWorkspace.scrollIndex + 1) << 6)) + 0xffff8000) & 0xffff0000),
         status = getAttackEffectIndex(),
         work->status = (u32)status,
         status < 0)) {
        sub_080C31E0(object, *(s32 *)(object + 0x24));
        return;
    }

    initSpriteGraphics(sprite, anim, (s32)(gAttackEffectAnimTable + *(u32 *)work * 12));
    {
        u8 *frameTable;
        s16 frame;
        frameTable = gAttackEffectFrameTable;
        frame = *(s16 *)(frameTable + *(u32 *)work * 2);
        setAnimationFrame(sprite, anim, frame, 1);
    }
    *(u16 *)(object + 2) |= 0x1000;
    *(u8 *)(object + *(s16 *)(object + 0x22) * 2 + 0x19) = zero;
    callbackSlot = gScriptCmdCallbackTable;
    commandPtr = object + 0x18;
    startScriptStep(commandPtr, object + 0x22, *callbackSlot);
    ++*(u8 *)(object + *(s16 *)(object + 0x22) * 2 + 0x19);
    commandPtr += *(s16 *)(object + 0x22) * 2;
    sub_080C31E0(object, *(s32 *)(*(u32 *)(object + 0x14) + *commandPtr * 4));
}
