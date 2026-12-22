extern u8 gSpriteKindTable[];
extern u8 gSpriteAnimDataTable[];
extern u8 gSubPaletteColors[];
extern u8 gEffectGfxTable[];
extern u8 gMainWorkspace[];

extern u8 D_08671BB0[];
extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s16);
extern void initSpriteGraphics(void *);
extern void *allocEffectPart(void);
extern void updateFacingFlipTimer(void *, void *, u16 *, s32, s32);
extern void updateEntitySubPalettes(void *, s32);
extern void setAnimationFrame(s32, void *, u16, u8);
extern s32 registerScriptObject(void *, u16);
extern void sub_080C31E0(s32, s32);
extern void invokeScriptStep(void *, void *, u32);
extern void sub_08045798(void);

typedef struct
{
    u32 m0;
    u32 m4;
    u8 pad8[0x38];
} Row_gCameraState;
typedef struct
{
    u8 head[0x1278];
    Row_gCameraState r[1];
} Rows_gCameraState;
extern Rows_gCameraState gCameraState;
typedef struct
{
    u8 pad0[0x18A8];
    u8 m18A8;
    u8 pad18A9[0x19];
    u16 m18C2;
} View_gMainWorkspace;
void sub_080450E8(u8 *entity)
{
int __repair_constant = 8;

    s16 dead_count_0 = 0;
    s16 dead_count_1 = 0;
    s16 dead_count_2 = 0;
    s16 dead_count_3 = 0;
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

  data = *(void **)(entity + 0xac);
  sprite = allocSpriteObject();
  if (sprite == 0)
    return;
  *(s32 *)(entity + 0x38) = sprite;
  allocWorkSlot(entity, 0, 0x58, 0);      dead_count_0++;
      dead_count_1++;
      dead_count_2++;
      dead_count_3++;
  state = *(u8 **)(entity + 0x3c);
  if (state == 0)
    return;
  animState = state + 0x34;
  *(u32 *)(state + 0x24) = *(u32 *)(entity + 0x24);
  *(u32 *)(entity + 0x24) = (u32)sub_08045798;
  *(s16 *)(state + 0x1c) = 0x60;
  temp = gSpriteKindTable + *(s16 *)(state + 0x1c) * 20;
  *(s32 *)(state + 0x18) = *(s16 *)(temp + 2);
  *(u32 *)(state + 8) = (u32)*(volatile s16 *)((u8 *)data + 4) << 16;
  *(u32 *)(state + 0xc) = (u32)*(volatile s16 *)((u8 *)data + 6) << 16;
  index = findKindIndex(0x60);
  *(s16 *)(state + 0x22) = index;
  if ((*(s16 *)(state + 0x22)) < 0)
    return;
  kind = *(s16 *)(state + 0x1c);
  gfx = gEffectGfxTable + kind * 12;
  initSpriteGraphics((void *)sprite);
  *(u8 **)(state + 0x28) = allocEffectPart();
  if (*(u8 **)(state + 0x28) == 0)
    return;
  *((*(u8 **)(state + 0x28)) + 1) = 0;
  *((*(u8 **)(state + 0x28)) + 2) = __repair_constant;
  *((*(u8 **)(state + 0x28)) + 3) = 1;
  *(u16 *)(*(u8 **)(state + 0x28) + 4) = *(u16 *)((gfx = gEffectGfxTable + kind * 40) + 0);
  *(u16 *)(*(u8 **)(state + 0x28) + 6) = *(u16 *)(gSubPaletteColors + 0);
  *(u16 *)(*(u8 **)(state + 0x28) + 8) = *(u16 *)(gSubPaletteColors + 2);
  do { *(u16 *)(*(u8 **)(state + 0x28) + 0xa) = *(u16 *)(gSubPaletteColors + 4);
  *(u16 *)(*(u8 **)(state + 0x28) + 0xc) = *(u16 *)(gSubPaletteColors + 6);
  *(u16 *)(*(u8 **)(state + 0x28) + 0xe) = *(u16 *)(gfx + 4);
  *(u32 *)(*(u8 **)(state + 0x28) + 0x10) = sprite;
  *(u16 *)(*(u8 **)(state + 0x28) + 0x14) = 0;
  handler = (*(u16 *)sprite & 0xc00); *(u16 *)sprite = handler | ((index << 6) + 0x200 | ((index + 8) << 12));
  *(u16 *)sprite |= ((View_gMainWorkspace *) gMainWorkspace)->m18C2;
  *(u32 *)(sprite + 0x1c) = 0x8000000a;
  {
    u32 value;
    value = (gCameraState.r[(u32)(((View_gMainWorkspace *) gMainWorkspace)->m18A8 + 1)].m0 + 0x8000) & 0xffff0000;
    *(u32 *)(sprite + 0x14) = *(u32 *)(state + 8) - value;
    value = (gCameraState.r[(u32)(((View_gMainWorkspace *) gMainWorkspace)->m18A8 + 1)].m4 - 0x8000) & 0xffff0000;
    *(u32 *)(sprite + 0x18) = *(u32 *)(state + 0xc) - value;
  }
  fxState = state + 0x48; } while (0);
  *(u16 *)(fxState + 2) = 0;
  *(u16 *)(fxState + 6) = 0;
  *(u8 **)(fxState + 8) = allocEffectPart();
  if (*(u8 **)(fxState + 8) == 0)
    return;
  *((*(u8 **)(fxState + 8)) + 1) = 0;
  *((*(u8 **)(fxState + 8)) + 2) = __repair_constant;
  *((*(u8 **)(fxState + 8)) + 3) = 1;
  gfx = gEffectGfxTable + kind * 40;
  *(u16 *)(*(u8 **)(fxState + 8) + 4) = *(u16 *)(gfx + 0);
  *(u16 *)(*(u8 **)(fxState + 8) + 6) = *(u16 *)(gSubPaletteColors + 0x10);
  *(u16 *)(*(u8 **)(fxState + 8) + 8) = *(u16 *)(gSubPaletteColors + 0x12);
  *(u16 *)(*(u8 **)(fxState + 8) + 0xa) = *(u16 *)(gSubPaletteColors + 0x14);
  *(u16 *)(*(u8 **)(fxState + 8) + 0xc) = *(u16 *)(gSubPaletteColors + 0x16);
  *(u16 *)(*(u8 **)(fxState + 8) + 0xe) = *(u16 *)(gfx + 6);
  *(u32 *)(*(u8 **)(fxState + 8) + 0x10) = sprite;
  *(u16 *)(*(u8 **)(fxState + 8) + 0x14) = 0;
  *(u8 **)(fxState + 0xc) = allocEffectPart();
  if (*(u8 **)(fxState + 0xc) == 0)
    return;
  *((*(u8 **)(fxState + 0xc)) + 1) = 0;
  *((*(u8 **)(fxState + 0xc)) + 2) = __repair_constant;
  gfx = gEffectGfxTable + kind * 40;
  *(u16 *)(*(u8 **)(fxState + 0xc) + 4) = *(u16 *)(gfx + 8);
  *((*(u8 **)(fxState + 0xc)) + 3) = 1;
  *(u16 *)(*(u8 **)(fxState + 0xc) + 6) = *(u16 *)(fxState + 0x18);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 8) = *(u16 *)(fxState + 0x1a);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0xa) = *(u16 *)(fxState + 0x1c);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0xc) = *(u16 *)(fxState + 0x1e);
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0xe) = *(u16 *)(gfx + 0xa);
  *(u32 *)(*(u8 **)(fxState + 0xc) + 0x10) = sprite;
  *(u16 *)(*(u8 **)(fxState + 0xc) + 0x14) = 0;
  updateFacingFlipTimer((void *)sprite, (void *)state, (u16 *)fxState, ((u32)gEffectGfxTable - 0x3c), 0x5a);
  updateEntitySubPalettes(entity, sprite);
  *(u16 *)(state + 4) = __repair_constant;
  setAnimationFrame(sprite, animState, 0, 1);
  registerScriptObject(entity, 0);
  step = (u8 *)((u32)(s16)(*(u16 *)(entity + 0x22)) * 2 + (u32)entity);
  step[0x19] = 0;
  invokeScriptStep(entity + 0x18, entity + 0x22, 0x08671BB0);
  handler = *(u32 *)(D_08671BB0 + (s32)(s16)(*(u16 *)(entity + 0x22)) * 2);
  step[0x19] = step[0x19] + 1;
  step = (u8 *)((u32)(s16)(*(u16 *)(entity + 0x22)) * 2 + (u32)entity);
  *(u8 *)(step + 0x19) = 0x22;
  *(u8 *)(step + 0x1a) = 0x23;
  sub_080C31E0((s32)entity, handler);
}
