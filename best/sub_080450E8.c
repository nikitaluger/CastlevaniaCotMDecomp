extern u8 gSpriteKindTable[];
extern u8 gSpriteAnimDataTable[];
extern u8 D_080CF58C[];
extern u8 gEffectGfxTable[];
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u8 D_08671BB0[];
extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s16 findKindIndex(s16);
extern void initSpriteGraphics(void *, void *, u8 *);
extern void *allocEffectPart(void);
extern void updateFacingFlipTimer(void *, void *, u16 *, s32, s32);
extern void sub_08045970(void *, s32);
extern void setAnimationFrame(s32, void *, u16, u8);
extern s32 registerScriptObject(void *, u16);
extern void sub_080C31E0(s32, s32);
extern void sub_080C31E4(void *, void *, u32);
extern void sub_08045798(void);

void sub_080450E8(u8 *entity)
{
  void *data;
  s32 sprite;
  u8 *state;
  u8 *animState;
  u8 *fxState;
  s32 index;
  u8 *gfx;
  u8 *step;
  u32 handler;
  s32 kind;
  u8 *temp;

  do { data = *(void **)(entity + 0xac); } while (0);
  sprite = allocSpriteObject();
  if (sprite == 0)
    return;
  *(s32 *)(entity + 0x38) = sprite;
  do { allocWorkSlot(entity, 0, 0x58, 0); } while (0);
  do { state = *(u8 **)(entity + 0x3c); } while (0);
  if (state == 0)
    return;
  animState = state + 0x34;
  *(u32 *)(state + 0x24) = *(u32 *)(entity + 0x24);
  *(u32 *)(entity + 0x24) = (u32)sub_08045798;
  *(s16 *)(state + 0x1c) = 0x60;
  temp = gSpriteKindTable + *(s16 *)(state + 0x1c) * 20;
  *(s32 *)(state + 0x18) = *(s16 *)(temp + 2);
  *(u32 *)(state + 8) = (u32)*(s16 *)((u8 *)data + 4) << 16;
  *(u32 *)(state + 0xc) = (u32)*(s16 *)((u8 *)data + 6) << 16;
  index = findKindIndex(0x60);
  *(s16 *)(state + 0x22) = index;
  if (index < 0)
    return;
  kind = *(s16 *)(state + 0x1c);
  gfx = gEffectGfxTable + kind * 12;
  initSpriteGraphics((void *)sprite, animState, gfx);
  *(u8 **)(state + 0x28) = allocEffectPart();
  if (*(u8 **)(state + 0x28) == 0)
    return;
  *((*(u8 **)(state + 0x28)) + 2) = 8;
  *((*(u8 **)(state + 0x28)) + 1) = 0;
  *((*(u8 **)(state + 0x28)) + 3) = 1;
  *(u16 *)(*(u8 **)(state + 0x28) + 4) = *(u16 *)((gfx = gEffectGfxTable + kind * 40) + 0);
  *(u16 *)(*(u8 **)(state + 0x28) + 6) = *(u16 *)(D_080CF58C + 0);
  *(u16 *)(*(u8 **)(state + 0x28) + 8) = *(u16 *)(D_080CF58C + 2);
  do { *(u16 *)(*(u8 **)(state + 0x28) + 0xa) = *(u16 *)(D_080CF58C + 4);
  *(u16 *)(*(u8 **)(state + 0x28) + 0xc) = *(u16 *)(D_080CF58C + 6);
  *(u16 *)(*(u8 **)(state + 0x28) + 0xe) = *(u16 *)(gfx + 4);
  *(u32 *)(*(u8 **)(state + 0x28) + 0x10) = sprite;
  *(u16 *)(*(u8 **)(state + 0x28) + 0x14) = 0;
  *(u16 *)sprite = (*(u16 *)sprite & 0xc00) | ((index << 6) + 0x200 | ((index + 8) << 12));
  *(u16 *)sprite |= *(u16 *)(gMainWorkspace + 0x18c2);
  *(u32 *)(sprite + 0x1c) = 0x8000000a;
  {
    u8 *base;
    u32 level;
    u32 *table;
    u32 value;
    base = gMainWorkspace + 0x18a8;
    level = (u32)(*(u8 *)base + 1) << 6;
    table = (u32 *)(gCameraState + 0x1278 + level);
    value = (*table + 0x8000) & 0xffff0000;
    *(u32 *)(sprite + 0x14) = *(u32 *)(state + 8) - value;
    table = (u32 *)(gCameraState + 0x127c + level);
    value = (*table - 0x8000) & 0xffff0000;
    *(u32 *)(sprite + 0x18) = *(u32 *)(state + 0xc) - value;
  }
  fxState = state + 0x48; } while (0);
  *(u16 *)(fxState + 2) = 0;
  *(u16 *)(fxState + 6) = 0;
  *(u8 **)(fxState + 8) = allocEffectPart();
  if (*(u8 **)(fxState + 8) == 0)
    return;
  *((*(u8 **)(fxState + 8)) + 1) = 0;
  *((*(u8 **)(fxState + 8)) + 2) = 8;
  *((*(u8 **)(fxState + 8)) + 3) = 1;
  gfx = gEffectGfxTable + kind * 40;
  *(u16 *)(*(u8 **)(fxState + 8) + 4) = *(u16 *)(gfx + 0);
  *(u16 *)(*(u8 **)(fxState + 8) + 6) = *(u16 *)(D_080CF58C + 0x10);
  *(u16 *)(*(u8 **)(fxState + 8) + 8) = *(u16 *)(D_080CF58C + 0x12);
  *(u16 *)(*(u8 **)(fxState + 8) + 0xa) = *(u16 *)(D_080CF58C + 0x14);
  *(u16 *)(*(u8 **)(fxState + 8) + 0xc) = *(u16 *)(D_080CF58C + 0x16);
  *(u16 *)(*(u8 **)(fxState + 8) + 0xe) = *(u16 *)(gfx + 6);
  *(u32 *)(*(u8 **)(fxState + 8) + 0x10) = sprite;
  *(u16 *)(*(u8 **)(fxState + 8) + 0x14) = 0;
  *(u8 **)(fxState + 0xc) = allocEffectPart();
  if (*(u8 **)(fxState + 0xc) == 0)
    return;
  *((*(u8 **)(fxState + 0xc)) + 2) = 8;
  *((*(u8 **)(fxState + 0xc)) + 1) = 0;
  *((*(u8 **)(fxState + 0xc)) + 3) = 1;
  gfx = gEffectGfxTable + kind * 40;
  *(u16 *)(*(u8 **)(fxState + 0xc) + 4) = *(u16 *)(gfx + 8);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 6) = *(u16 *)(fxState + 0x18);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 8) = *(u16 *)(fxState + 0x1a);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0xa) = *(u16 *)(fxState + 0x1c);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0xc) = *(u16 *)(fxState + 0x1e);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0xe) = *(u16 *)(gfx + 0xa);
  *(u32 *)(*(u8 **)(fxState + 0xc) + 0x10) = sprite;
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0x14) = 0;
  updateFacingFlipTimer((void *)sprite, (void *)state, (u16 *)fxState, ((u32)gEffectGfxTable - 0x3c), 0x5a);
  do { sub_08045970(entity, sprite); } while (0);
  *(u16 *)(state + 4) = 8;
  setAnimationFrame(sprite, animState, 0, 1);
  do { registerScriptObject(entity, 0); } while (0);
  step = (u8 *)((u32)(s16)(*(u16 *)(entity + 0x22)) * 2 + (u32)entity);
  step[0x19] = 0;
  do { do { sub_080C31E4(entity + 0x18, entity + 0x22, 0x08671BB0); } while (0); } while (0);
  do { handler = *(u32 *)(D_08671BB0 + (s32)(s16)(*(u16 *)(entity + 0x22)) * 2); } while (0);
  step[0x19] = step[0x19] + 1;
  step = (u8 *)((u32)(s16)(*(u16 *)(entity + 0x22)) * 2 + (u32)entity);
  *(u8 *)(step + 0x19) = 0x22;
  *(u8 *)(step + 0x1a) = 0x23;
  do { do { sub_080C31E0((s32)entity, handler); } while (0); } while (0);
}
