extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern void setSpriteFlipForDirection(u8 *, s32);
extern void _call_via_r1(u8 *, s32);
extern void startScriptStep(u8 *, u8 *, void *);

typedef struct {
    u8 _0[4];
    u16 baseTile;
    u16 extra;
    u8 _8[0x20];
} AnimEnt750;

void sub_0802C750(u8 *entity) {
    u8 *obj;
    u8 *work;
    u8 *anim;
    u8 *animTable;
    u8 *mw;
    u8 *cam;
    u16 *affine;
    AnimEnt750 *gfx;
    u16 seed;
    s32 kind;
    s32 direction;
    u32 attrs;
    u32 zero;
    u32 one;

    obj = allocSpriteObject();
    if ((obj == NULL) ||
        ((*(u8 **)(entity + 0x38) = obj, allocWorkSlot(entity, 0, 0x4C, 0), work = *(u8 **)(entity + 0x3C), work == NULL) ||
         (anim = work + 0x34, *(u8 **)(work + 0x24) = *(u8 **)(entity + 0x24), *(u32 **)(entity + 0x24) = (u32 *)0x0802CB3D, seed = *(u16 *)(entity + 0x7C), zero = 0, *(u16 *)(work + 0x1C) = seed, one = 1, *(u32 *)(work + 0x18) = one, *(u32 *)(work + 8) = (u32)((s32)(*(s16 *)(entity + 0x4C)) << 16), *(u32 *)(work + 0xC) = (u32)((s32)(*(s16 *)(entity + 0x54)) << 16), kind = findKindIndex((s16)*(u16 *)(work + 0x1C)), *(u16 *)(work + 0x22) = (u16)kind, (s32)(kind << 16) < 0) ||
         (animTable = (u8 *)0x080CD400, initSpriteGraphics(obj, anim, (s32)animTable + (s16)*(u16 *)(work + 0x1C) * 0xC), *(u8 **)(work + 0x28) = allocEffectPart(), (*(u8 **)(work + 0x28) == NULL)))) {
        _call_via_r1(entity, *(s32 *)(entity + 0x24));
        return;
    }

    *(u8 *)(*(u8 **)(work + 0x28) + 1) = (u8)zero;
    *(u8 *)(*(u8 **)(work + 0x28) + 2) = 8;
    *(u8 *)(*(u8 **)(work + 0x28) + 3) = (u8)one;
    gfx = (AnimEnt750 *)0x080CBDD0;
    *(u16 *)(*(u8 **)(work + 0x28) + 4) = gfx[(s16)*(u16 *)(work + 0x1C)].baseTile;
    affine = (u16 *)0x080CEA28;
    *(u16 *)(*(u8 **)(work + 0x28) + 6) = affine[0];
    *(u16 *)(*(u8 **)(work + 0x28) + 8) = affine[1];
    *(u16 *)(*(u8 **)(work + 0x28) + 10) = affine[2];
    *(u16 *)(*(u8 **)(work + 0x28) + 12) = affine[3];
    *(u16 *)(*(u8 **)(work + 0x28) + 14) = gfx[(s16)*(u16 *)(work + 0x1C)].extra;
    *(u32 *)(*(u8 **)(work + 0x28) + 0x10) = (u32)obj;
    *(u16 *)(*(u8 **)(work + 0x28) + 0x14) = (u16)zero;

    attrs = (*(u16 *)obj & 0xC00) |
            (((s32)*(s16 *)(work + 0x22) << 6) + 0x200) |
            (((u16)*(u16 *)(work + 0x22) + 8) << 12);
    *(u16 *)obj = (u16)attrs;
    mw = (u8 *)0x02025FF0;
    *(u16 *)obj = (u16)(attrs | *(u16 *)(mw + 0x18C2));
    *(u32 *)(obj + 0x1C) = 0x8000000A;
    cam = (u8 *)0x02021E90;
    *(u32 *)(obj + 0x14) = *(u32 *)(work + 8) -
        ((*(u32 *)(cam + 0x1278 + ((*(u8 *)(mw + 0x18A8) + 1) << 6)) + 0x8000) & 0xFFFF0000);
    *(u32 *)(obj + 0x18) = *(u32 *)(work + 0xC) -
        ((*(u32 *)(cam + 0x127C + ((*(u8 *)(mw + 0x18A8) + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000);

    *(u16 *)(work + 0x48) = (u16)one;
    direction = *(s32 *)(entity + 0x5C);
    *(u32 *)(work + 0x10) = (u32)direction;
    *(u32 *)(work + 0x14) = *(u32 *)(entity + 0x6C);
    setSpriteFlipForDirection(obj, direction);
    *(u16 *)(obj + 0x28) = 0x24;
    *(u16 *)(work + 4) = 2;
    *(u16 *)entity = (u16)(*(u16 *)entity | 0x1000);
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = (u8)zero;
    startScriptStep(entity + 0x18, entity + 0x22, *(void **)0x08671BB0);
}
