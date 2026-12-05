extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern void initSpriteGraphics(u8 *, u8 *, u8 *);
extern void setAnimationFrame(u8 *, u8 *, s32, s32);
extern u8 *allocEffectPart(void);
extern void sub_0805D90C(u8 *);
extern void _call_via_r1(u8 *, s32);
extern void startScriptStep(u8 *, u8 *, s32);
extern u8 gParamEffectAnimData[];
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern s32 gScriptCmdCallbackTable;

struct EffectPart {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u32 f10;
    u16 f14;
};
struct Body {
    u8 pad0[8];
    u32 x;
    u32 y;
    u8 pad1[8];
    u32 flags;
    u8 pad2[8];
    u32 next;
    struct EffectPart *part;
};
struct WorkCell {
    u32 next;
    u16 low;
};

void sub_0805D354(u8 *entity)
{
    u8 *sprite;
    struct Body *body;
    u8 *gfxInit;
    u8 *params;
    u8 *work;
    u8 *animIdx;
    u8 *camera;
    u8 *extra_w2;
    u32 coordIdx;
    s32 zero;
    s32 slot;
    s16 slot_w1;
    s16 slot_w2;
    u8 command;
    s32 *callbacks;

    params = entity + 0x4C;
    sprite = allocSpriteObject();
    if (sprite == 0) {
      _call_via_r1(entity, *(u32 *)(entity + 0x24));
    goto done;
    }
    *(u32 *)(entity + 0x38) = (u32)sprite;
    allocWorkSlot(entity, 0, 0x54, 0);
    body = *(struct Body **)(entity + 0x3C);
    if (body == 0) {
      _call_via_r1(entity, *(u32 *)(entity + 0x24));
    goto done;
    }
    gfxInit = (u8 *)body + 0x34;
    body->next = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)sub_0805D90C;
    body->flags = 1;
    body->x = *(u32 *)(entity + 0x4C);
    body->y = *(u32 *)(params + 4);
    initSpriteGraphics(sprite, gfxInit, gParamEffectAnimData);
    setAnimationFrame(sprite, gfxInit, 0x4E, 1);
    body->part = (struct EffectPart *)allocEffectPart();
    if (body->part == 0) {
      _call_via_r1(entity, *(u32 *)(entity + 0x24));
    goto done;
    }
    goto main;
main:
    zero = 0;
    body->part->f1 = zero;
    body->part->f2 = 0x80;
    body->part->f3 = zero;
    body->part->f4 = zero;
    body->part->f6 = 5;
    body->part->f8 = 5;
    body->part->fA = zero;
    body->part->fC = 0xFFFA;
    body->part->fE = zero;
    body->part->f10 = (u32)sprite;
    work = gMainWorkspace;
    body->part->f14 = zero;
    *(u16 *)sprite = *(u16 *)sprite | *(u16 *)(work + 0x18C2);
    *(u32 *)(sprite + 0x1C) = 0x08000007;
    camera = gCameraState;
    animIdx = work + 0x18A8; slot = ((u32)*animIdx + 1);
    coordIdx = slot * 0x40;
    *(u32 *)(sprite + 0x14) = body->x - ((*(u32 *)(camera + 0x1278 + coordIdx) + 0x8000) & 0xFFFF0000);
    *(u32 *)(sprite + 0x18) = body->y - ((*(u32 *)(camera + 0x127C + coordIdx) + 0xFFFF8000) & 0xFFFF0000);
    *(u16 *)(sprite + 4) = 0x200;
    *(u16 *)(sprite + 6) = 0x200;
    extra_w2 = (u8 *)body + 0x48;
    *(u32 *)((u8 *)body + 0x14) = 0x20000;
    *(u32 *)(extra_w2 + 4) = zero;
    *(u16 *)extra_w2 = 0x258;
    *(u32 *)(extra_w2 + 8) = 0x16C1;
    *(u32 *)((u8 *)body + 0x14) = 0xFFFE8000;
    {
        u8 *p = *(u8 **)(work + 0x1780);
        u16 f = *(u16 *)(*(u32 *)(p + 0x38) + 2);
        if ((f & 0x10) != 0)
            *(u32 *)((u8 *)body + 0x10) = 0x10000;
        else
            *(u32 *)((u8 *)body + 0x10) = 0xFFFF0000;
    }
    *(u16 *)(entity + 2) |= 0x1000;
    slot = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + slot * 2) = zero;
    callbacks = gScriptCmdCallbackTable;
    do { do { startScriptStep(entity + 0x18, entity + 0x22, *callbacks); } while (0); } while (0);
    slot_w1 = *(s16 *)(entity + 0x22);
    *(u8 *)(entity + 0x19 + slot_w1 * 2) += 1;
    slot_w2 = *(s16 *)(entity + 0x22);
    command = *(u8 *)(entity + 0x18 + slot_w2 * 2);
    do { do { _call_via_r1(entity, *(u32 *)(*(u32 *)(entity + 0x14) + command * 4)); } while (0); } while (0);
done:
    return;
}
