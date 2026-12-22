struct TargetEntity
{
  u8 _0[2];
  u16 flags;
  u8 _04[0x10];
  u32 dispatch;
  u8 _18[0xA];
  s16 step;
  u32 script;
  u8 _28[0x10];
  u32 object;
  u32 part;
  u8 _40[0xC];
  s32 x;
  u8 _50[0xC];
  s32 y;
  u8 _60[0xC];
  s32 f6C;
  u8 _70[0xC];
  u8 variant;
};
struct TargetWork
{
  u8 _0[8];
  s32 x;
  s32 y;
  s32 f10;
  u32 f14;
  u8 _18[4];
  s16 kind;
  u8 _1E[4];
  s16 animSlot;
  u32 updateCb;
  u32 part1;
  u8 _2C[0x1C];
  u32 part2;
  u32 part3;
};
struct TargetSprite
{
  u16 graphics;
  u8 _02[0x12];
  u32 x;
  u32 y;
  u32 typeFlags;
};
struct TargetLayer
{
  u8 b0;
  u8 b1;
  u8 b2;
  u8 b3;
  u16 attr0;
  u16 attr1;
  u16 attr2;
  u16 attr3;
  u16 attr4;
  u16 attr5;
  u32 sprite;
};
struct TargetKindEntry
{
  u8 _0[4];
  u16 gfxIndex;
  u16 palette;
  u8 _8[0x20];
};
void *allocSpriteObject(void);
void allocWorkSlot(void *, u32, u32, u32);
void installUpdateHandler(void *, void *, void *);
void sub_0804A488(void);
u32 findKindIndex(s32);
void initSpriteGraphics(void *, void *, void *);
void setAnimationFrame(void *, void *, u32, u32);
void sub_08014668(void *, s32);
void *allocEffectPart(void);
void sub_080C31E0(void *, u32);
void invokeScriptStep(void *, void *, u32);
void sub_0804A0F0(struct TargetEntity *entity)
{
  struct TargetSprite *sprite;
  struct TargetWork *work;
  u8 *animData;
  u8 *layerPtrs;
  u8 *animAttrs;
  u8 *animAttrs2;
  u8 *animAttrs3;
  u8 *kindAttrTable;
  u8 *kindTable;
  u32 graphics_1;
  u32 graphics_2;
  u32 sep_graphics1;
  u32 animSlot;
  u8 *workspace;
  u8 *pt;
  u32 idx_1;
  volatile int idx_w1;
  s32 step;
  s32 step_w1;
  s32 step_w2;
  u8 *p19;
  u8 *p19_w1;
  u32 *timerTable;
  u8 *scriptData;
  u8 *stepPtr;
  sprite = (struct TargetSprite *) allocSpriteObject();
  if (sprite == NULL)
  {
    sub_080C31E0(entity, *((u32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  entity->object = (u32) sprite;
  allocWorkSlot(entity, 0, 0x50, 0);
  if ((*((vu32 *) (((u8 *) entity) + 0x3C))) == 0)
  {
    sub_080C31E0(entity, *((u32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  *((u32 *) (((u8 *) sprite) + 0x1C)) = 0x8000000B;
  work = (struct TargetWork *) (*((u32 **) (((u8 *) entity) + 0x3C)));
  animData = (u8 *) work;
  animData += 0x34;
  layerPtrs = (u8 *) (0x48 + ((u32) work));
  installUpdateHandler(entity, work, (void *) (&sub_0804A488));
  kindTable = (u8 *) 0x080CF95C;
  work->kind = *((u32 *) (kindTable + (((u32) (*(((u8 *) entity) + 0x7C))) * 4)));
  work->x = entity->x;
  work->y = entity->y;
  work->f10 = entity->f6C;
  work->f14 = 0x20000;
  animSlot = findKindIndex(work->kind);
  work->animSlot = animSlot;
  {
    if (((s32) (animSlot << 16)) < 0)
    {
      sub_080C31E0(entity, *((u32 *) (((u8 *) entity) + 0x24)));
      return;
    }
    graphics_1 = ((u32) (((s32) work->animSlot) << 6)) + 0x200; idx_1 = (animSlot + 8) << 12; graphics_1 |= idx_1; sprite->graphics = (u16) graphics_1; workspace = (u8 *) 0x02025FF0; do { animAttrs = (void *) (*((u16 *) (workspace + 0x18C2))); } while (0); do { sep_graphics1 = ((u32) animAttrs) | graphics_1; } while (0); graphics_2 = sep_graphics1; sprite->graphics = (u16) graphics_2;
    initSpriteGraphics(sprite, animData, (void *) (0x080CD400 + ((u32) (work->kind * 12))));
    setAnimationFrame(sprite, animData, 0x12, 0);
    sub_08014668(sprite, work->f10);
    do { animAttrs = (u8 *) 0x080CF944; } while (0); work->part1 = (u32) allocEffectPart();
    if (work->part1 == 0)
    {
      sub_080C31E0(entity, *((u32 *) (((u8 *) entity) + 0x24)));
      return;
    }
    ((u8 *) work->part1)[1] = 5;
    ((u8 *) work->part1)[2] = 8;
    ((u8 *) work->part1)[3] = 1; kindAttrTable = (u8 *) 0x080CBDD0;
    ((struct TargetLayer *) work->part1)->attr0 = ((struct TargetKindEntry *) (kindAttrTable + ((u32) (work->kind * 40))))->gfxIndex;
    do { ((struct TargetLayer *) work->part1)->attr1 = *((u16 *) (&animAttrs[0])); ((struct TargetLayer *) work->part1)->attr2 = *((u16 *) (&animAttrs[2])); } while (0);
  }
  ((struct TargetLayer *) work->part1)->attr3 = *((u16 *) (&animAttrs[4]));
  ((struct TargetLayer *) work->part1)->attr4 = *((u16 *) (&animAttrs[6]));
  ((struct TargetLayer *) work->part1)->attr5 = ((struct TargetKindEntry *) (kindAttrTable + ((u32) (work->kind * 40))))->palette;
  *((u32 *) (((u8 *) work->part1) + 0x10)) = (u32) sprite;
  ;
  work->part2 = (u32) allocEffectPart();
  if (work->part2 == 0)
  {
    sub_080C31E0(entity, *((u32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  ((u8 *) work->part2)[1] = 5;
  ((u8 *) work->part2)[2] = 8;
  ((u8 *) work->part2)[3] = 1;
  ((struct TargetLayer *) work->part2)->attr0 = ((struct TargetKindEntry *) (kindAttrTable + ((u32) (work->kind * 40))))->gfxIndex;
  ((struct TargetLayer *) work->part2)->attr1 = *((u16 *) (&animAttrs[8]));
  ((struct TargetLayer *) work->part2)->attr2 = *((u16 *) (&(animAttrs + 8)[2]));
  ((struct TargetLayer *) work->part2)->attr3 = *((u16 *) (&(animAttrs + 8)[4]));
  ((struct TargetLayer *) work->part2)->attr4 = *((u16 *) (&(animAttrs + 8)[6]));
  ((struct TargetLayer *) work->part2)->attr5 = ((struct TargetKindEntry *) (kindAttrTable + ((u32) (work->kind * 40))))->palette;
  *((u32 *) (((u8 *) work->part2) + 0x10)) = (u32) sprite;
  animAttrs3 = animAttrs + 0x10;
  *((u32 *) (layerPtrs + 4)) = (u32) allocEffectPart();
  if ((*((u32 *) (layerPtrs + 4))) == 0)
  {
    sub_080C31E0(entity, *((u32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  goto cont;
  cont:
  ((u8 *) (*((u32 **) (layerPtrs + 4))))[1] = 5;

  ((u8 *) (*((u32 **) (layerPtrs + 4))))[2] = 8;
  ((u8 *) (*((u32 **) (layerPtrs + 4))))[3] = 1;
  ((struct TargetLayer *) (*((u32 **) (layerPtrs + 4))))->attr0 = ((struct TargetKindEntry *) (kindAttrTable + ((u32) (20 * (work->kind * 2)))))->gfxIndex;
  ((struct TargetLayer *) (*((u32 **) (layerPtrs + 4))))->attr1 = *((u16 *) (&animAttrs[16]));
  ((struct TargetLayer *) (*((u32 **) (layerPtrs + 4))))->attr2 = *((u16 *) (&animAttrs3[2]));
  ((struct TargetLayer *) (*((u32 **) (layerPtrs + 4))))->attr3 = *((u16 *) (&animAttrs3[4]));
  ((struct TargetLayer *) (*((u32 **) (layerPtrs + 4))))->attr4 = *((u16 *) (&animAttrs3[6]));
  ((struct TargetLayer *) (*((u32 **) (layerPtrs + 4))))->attr5 = ((struct TargetKindEntry *) (kindAttrTable + ((u32) (work->kind * 40))))->palette;
  *((u32 *) (((u8 *) (*((u32 **) (layerPtrs + 4)))) + 0x10)) = (u32) sprite;
  pt = (u8 *) 0x02021E90;
  graphics_1 = (((u32) (*(workspace + 0x18A8))) + 1) * 0x40;
  sprite->x = work->x - (((*((u32 *) ((pt + 0x1278) + graphics_1))) + 0x8000) & 0xFFFF0000);
  idx_w1 = (((u32) (*(workspace + 0x18A8))) + 1) * 0x40;
  sprite->y = work->y - (((*((u32 *) ((pt + 0x127C) + idx_w1))) + 0xFFFF8000) & 0xFFFF0000);
  entity->flags |= 0x1000;
  {
    step = *((s16 *) (((u8 *) entity) + 0x22));
    step = step * 2;
  }
  {
    *(((u8 *) entity) + (((u32) step) + 0x19)) = 0;
  }
  timerTable = (u32 *) 0x08671BB0;
  scriptData = ((u8 *) entity) + 0x18;
  stepPtr = ((u8 *) entity) + 0x22;
  invokeScriptStep(scriptData, stepPtr, *timerTable);
  step_w1 = *((s16 *) stepPtr);
  step_w1 = step_w1 * 2;
  p19 = (u8 *) (((u8 *) entity) + ((u32) step_w1));
  p19[0x19] = p19[0x19] + 1;
  step_w2 = *((s16 *) stepPtr);
  p19_w1 = scriptData + ((u32) (step_w2 * 2));
  sub_080C31E0(entity, *((u32 *) ((((u32) (*p19_w1)) * 4) + entity->dispatch)));
}

