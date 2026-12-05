extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void setAnimationFrame(u8 *, u8 *, s16, s32);
extern void *allocEffectPart(void);
extern void installUpdateHandler(u8 *, u8 *, void *);
extern void updateScriptedEffectObject(void);
extern void sub_080C31E0(u8 *, void *);
extern void startScriptStep(u8 *, u8 *, u32);

struct EffectPart
{
  u8 unk0;
  u8 kind;
  u8 layer;
  u8 priority;
  u16 gfxIndex;
  u16 anim0;
  u16 anim1;
  u16 anim2;
  u16 anim3;
  u16 palette;
  u32 object;
  u16 tail;
};
struct EffectWork
{
  u8 unk0[8];
  s32 worldX;
  s32 worldY;
  u32 radiusA;
  u32 radiusB;
  u32 state;
  s16 kind;
  u8 unk1E[4];
  s16 slot;
  u32 updateCb;
  struct EffectPart *gfx;
};
struct ScriptedObject
{
  u8 unk0[2];
  u16 flags;
  u8 unk4[0x22 - 4];
  s16 index;
  u8 unk24[0x38 - 0x24];
  u8 *sprite;
  struct EffectWork *work;
  u8 unk40[0x4C - 0x40];
  s32 worldX;
  u8 unk50[0x5C - 0x50];
  s32 worldY;
  u8 unk60[0x7C - 0x60];
  u8 variant;
  u8 unk7D[0x8C - 0x7D];
  u32 initialized;
};
struct GameState
{
  u8 unk0[0x18A8];
  u8 unk18A8;
  u8 unk18A9[0x19];
  u16 renderFlags;
};
extern struct GameState gMainWorkspace;
struct ScrollState
{
  u8 unk0[0x1278];
  u32 cameraX;
  u32 cameraY;
};
extern struct ScrollState gCameraState;
struct EffectTemplate
{
  u8 unk0[4];
  u16 gfxIndex;
  u16 palette;
  u8 unk8[0x28 - 8];
};
extern struct EffectTemplate gEffectGfxTable[];
extern u8 gSpriteAnimDataTable[];
extern u16 D_080CFAC0[];
extern u32 D_080CFAC8[];
extern u32 gScriptCmdCallbackTable[];

void sub_08052884(struct ScriptedObject *arg0)
{
  u8 *sprite;
  struct EffectWork *work;
  struct EffectWork *workCheck;
  u8 *animState;
  s32 kindIndex;
  u32 gfxFlagsValue;
  u32 zero;
  u16 *animTable;
  u8 *statePtr;
  u8 *camera;
  u8 *workspace;
  u8 *scrollX;
  u8 *scrollY;
  u32 scrollIdx;
  u8 *scriptPtr;
  u8 *scriptBytePtr;
  u32 *scriptOps;
  u32 *radiusTable;
  u8 *variantPtr;

  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    goto fail;
  }
  arg0->sprite = sprite;
  allocWorkSlot((u8 *) arg0, 0, 0x48, 0);
  workCheck = *((struct EffectWork * volatile *) (((u8 *) arg0) + 0x3C));
  if (workCheck == NULL)
  {
    goto fail;
  }
  *((u32 *) (((u8 *) sprite) + 0x1C)) = 0x80000009;
  work = arg0->work;
  animState = ((u8 *) work) + 0x34;
  installUpdateHandler((u8 *) arg0, (u8 *) work, (void *) updateScriptedEffectObject);
  zero = 0;
  work->kind = 0x33;
  work->worldX = arg0->worldX;
  work->worldY = arg0->worldY;
  radiusTable = D_080CFAC8;
  variantPtr = ((u8 *) arg0) + 0x70;
  *((u32 *) (((u8 *) work) + 0x10)) = radiusTable[*variantPtr * 2] * (s32)(s8) *(((u8 *) arg0) + 0x6C);
  radiusTable += 1;
  *((u32 *) (((u8 *) work) + 0x14)) = radiusTable[*variantPtr * 2];
  kindIndex = findKindIndex(0x33);
  work->slot = kindIndex;
  if (((s32) (kindIndex << 16)) < 0)
  {
    goto fail;
  }
  gfxFlagsValue = (((s32) work->slot) << 6) + 0x200;
  gfxFlagsValue |= (kindIndex + 8) << 12;
  *((u16 *) sprite) = (u16) gfxFlagsValue;
  statePtr = (u8 *) (&gMainWorkspace);
  *((u16 *) sprite) = (u16) (gfxFlagsValue | *((u16 *) (statePtr + 0x18C2)));
  initSpriteGraphics(sprite, animState, (0x080CD400) + (work->kind * 0xC));
  setAnimationFrame(sprite, animState, 0xB, 0);
  animTable = (u16 *) D_080CFAC0;
  work->gfx = allocEffectPart();
  if (work->gfx != NULL)
  {
    goto main;
  }
fail:
  sub_080C31E0((u8 *) arg0, (void *) *((s32 *) (((u8 *) arg0) + 0x24)));
  goto end;
main:
  work->gfx->kind = 1;
  work->gfx->layer = (u8) zero;
  work->gfx->priority = (u8) zero;
  work->gfx->gfxIndex = gEffectGfxTable[work->kind].gfxIndex;
  work->gfx->anim0 = animTable[0];
  work->gfx->anim1 = animTable[1];
  work->gfx->anim2 = animTable[2];
  work->gfx->anim3 = animTable[3];
  work->gfx->palette = gEffectGfxTable[work->kind].palette;
  work->gfx->object = (u32) sprite;
  camera = (u8 *) (&gCameraState);
  workspace = (u8 *) (&gMainWorkspace);
  workspace += 0x18A8;
  scrollIdx = ((u32) *workspace + 1) * 0x40;
  scrollX = camera + 0x1278;
  *((u32 *) (((u8 *) sprite) + 0x14)) = *((u32 *) (((u8 *) work) + 0x08)) - ((*((u32 *) (scrollX + scrollIdx)) + 0x8000) & 0xFFFF0000);
  scrollIdx = ((u32) *workspace + 1) * 0x40;
  scrollY = camera + 0x127C;
  *((u32 *) (((u8 *) sprite) + 0x18)) = *((u32 *) (((u8 *) work) + 0x0C)) - ((*((u32 *) (scrollY + scrollIdx)) + 0xFFFF8000) & 0xFFFF0000);
  arg0->flags |= 0x1000;
  scriptBytePtr = (u8 *) ((u32) (2 * arg0->index) + (u32) arg0) + 0x19;
  *scriptBytePtr = (u8) zero;
  scriptOps = (u32 *) gScriptCmdCallbackTable;
  scriptPtr = ((u8 *) arg0) + 0x18;
  startScriptStep(scriptPtr, ((u8 *) arg0) + 0x22, *scriptOps);
  scriptBytePtr = (u8 *) ((u32) (2 * arg0->index) + (u32) arg0) + 0x19;
  *scriptBytePtr = (u8) ((*scriptBytePtr) + 1);
  scriptPtr += (u32) (2 * arg0->index);
  {
    u8 opcode = *scriptPtr;
    void *handler = ((void **) (*((void **) (((u8 *) arg0) + 0x14))))[opcode];
    sub_080C31E0((u8 *) arg0, handler);
  }
end:
  ;
}
