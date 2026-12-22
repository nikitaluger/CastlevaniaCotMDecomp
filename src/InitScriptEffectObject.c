extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern void setAnimationFrame(u8 *, u8 *, s32, s32);
extern void setSpriteFlipForDirection(u8 *, u32);
extern void sub_080C31E0(void *, u32);
extern void invokeScriptStep(void *, void *, u32);
extern u32 *gScriptCallbackTable;
extern u8 gSpriteAnimDataTable[];
struct E
{
  u8 _0;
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
struct P
{
  u8 _0[8];
  s32 f8;
  s32 fC;
  u32 f10;
  u32 f14;
  u32 f18;
  s16 f1C;
  u8 _1E[4];
  s16 f22;
  u32 f24;
  struct E *f28;
};
struct Arg0
{
  u8 _0[2];
  u16 f2;
  u8 _4[0x22 - 4];
  s16 f22;
  u8 _24[0x38 - 0x24];
  u8 *f38;
  struct P *f3C;
  u8 _40[0x4C - 0x40];
  s16 f4C;
  u8 _4E[6];
  s16 f54;
  u8 _56[0x5C - 0x56];
  u32 f5C;
  u8 _60[0x6C - 0x60];
  u32 f6C;
};
struct S_02025FF0
{
  u8 _0[0x18A8];
  u8 f18A8;
  u8 _18A9[0x19];
  u16 f18C2;
};
extern struct S_02025FF0 gMainWorkspace;
struct S_02021E90
{
  u8 _0[0x1278];
  u32 f1278;
  u32 f127C;
};
extern struct S_02021E90 gCameraState;
struct TBL
{
  u8 _0[4];
  u16 f4;
  u16 f6;
  u8 _8[0x28 - 8];
};
extern struct TBL gEffectGfxTable[];
extern u16 D_080CF9D4[];
/** Initializes a scripted effect object: allocates sprite/work/effect parts,
 *  sets graphics/animation and camera-relative positions, then advances script state. */
void InitScriptEffectObject(struct Arg0 *ctx)
{
  u8 *new_var;
  u8 *p18;
  u8 *sprite;
  struct P *work;
  u8 *animData;
  u8 *effectPart;
  s32 kindIndex;
  u32 tmp;
  u32 zero;
  u8 *cameraBase;
  sprite = allocSpriteObject();
  work = NULL;
  effectPart = NULL;
  kindIndex = 0;
  if ((((sprite == NULL) || ((ctx->f38 = sprite, allocWorkSlot((u8 *)ctx, 0, 0x48, 0), work = ctx->f3C, work == NULL))) || ((animData = ((u8 *)work) + 0x34, work->f24 = *((u32 *) (((u8 *)ctx) + 0x24)), *((u32 *) (((u8 *)ctx) + 0x24)) = 0x0804DBFD, zero = 0, work->f1C = 0x4E, work->f18 = 1, work->f8 = ctx->f4C << 16, work->fC = ctx->f54 << 16, kindIndex = findKindIndex(0x4E), work->f22 = kindIndex, ((s32)(kindIndex << 16)) < 0))) || ((initSpriteGraphics(sprite, animData, ((s32)gSpriteAnimDataTable) + (work->f1C * 0xC)), effectPart = allocEffectPart(), work->f28 = (struct E *)effectPart, effectPart == NULL)))
  {
    sub_080C31E0((u8 *)ctx, *((s32 *) (((u8 *)ctx) + 0x24)));
    return;
  }
  work->f28->f1 = zero;
  work->f28->f2 = 8;
  work->f28->f3 = 1;
  work->f28->f4 = gEffectGfxTable[work->f1C].f4;
  work->f28->f6 = D_080CF9D4[0];
  work->f28->f8 = D_080CF9D4[1];
  work->f28->fA = D_080CF9D4[2];
  work->f28->fC = D_080CF9D4[3];
  work->f28->fE = gEffectGfxTable[work->f1C].f6;
  work->f28->f10 = (u32)sprite;
  work->f28->f14 = 0;
  tmp = ((*((u16 *)sprite)) & 0xC00) | ((((*((s16 *) (((u8 *)work) + 0x22))) << 6) + 0x200) | (((*((u16 *) (((u8 *)work) + 0x22))) + 8) << 12));
  *((u16 *)sprite) = tmp;
  *((u16 *)sprite) = tmp | gMainWorkspace.f18C2;
  *((u32 *)(sprite + 0x1C)) = 0x8000000A;
  cameraBase = (u8 *)(&gCameraState);
  {
    u32 k = 0x1278;
    *((u32 *)(sprite + 0x14)) = work->f8 - (((*((u32 *)((cameraBase + k) + ((gMainWorkspace.f18A8 + 1) << 6)))) + 0x8000) & 0xFFFF0000);
  }
  {
    u32 k = 0x127C;
    *((u32 *)(sprite + 0x18)) = work->fC - (((*((u32 *)((cameraBase + k) + ((gMainWorkspace.f18A8 + 1) << 6)))) + 0xFFFF8000) & 0xFFFF0000);
  }
  *((u32 *)(((u8 *)work) + 0x10)) = ctx->f5C;
  *((u32 *)(((u8 *)work) + 0x14)) = ctx->f6C;
  setSpriteFlipForDirection(sprite, work->f10);
  setAnimationFrame(sprite, animData, 9, 0);
  ctx->f2 |= 0x1000;
  *((u8 *)((((u8 *)ctx) + (2 * ctx->f22)) + 0x19)) = zero;
  {
    u32 *fp = (u32 *)0x08671BB0;
    p18 = ((u8 *)ctx) + 0x18;
    invokeScriptStep(p18, ((u8 *)ctx) + 0x22, *fp);
  }
  *((u8 *)((((u8 *)ctx) + (2 * ctx->f22)) + 0x19)) = (*((u8 *)((((u8 *)ctx) + (2 * ctx->f22)) + 0x19))) + 1;
  new_var = (u8 *)ctx;
  p18 = p18 + (2 * ctx->f22);
  sub_080C31E0((u8 *)ctx, *((u32 *)((*((u32 *)(new_var + 0x14))) + (4 * (*p18)))));
}
