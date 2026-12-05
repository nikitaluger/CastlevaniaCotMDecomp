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
  u8 unk60[0x70 - 0x60];
  u8 initialized;
  u8 unk71[0x7C - 0x71];
  u8 variant;
  u8 unk7D[0x8C - 0x7D];
  u32 initialized2;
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
extern u8 gSpriteKindTable[];
extern u16 D_080CFAA0[];
extern u8 gSpriteAnimDataTable[];
extern u32 gScriptCmdCallbackTable[];

void sub_08051120(struct ScriptedObject *arg0)
{
  u8 *sprite;
  struct EffectWork *work;
  struct EffectWork *workCheck;
  u8 *animState;
  s32 kindIndex;
  u32 zero;
  u16 *animTable;
  u8 *globalAddr;
  u8 *otherPtr;
  u8 *otherPtr2;
  u16 *attrs;
  u8 *statePtr;
  u8 *workspace;
  u8 *gfxTbl;
  u8 *camera;
  u8 *scrollX;
  u8 *scrollY;
  u32 scrollIdx;
  u8 *scriptPtr;
  u8 *scriptBytePtr;
  u32 *scriptOps;
  u8 opcode;
  void *handler;

  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    goto fail;
  }
  arg0->sprite = sprite;
  allocWorkSlot((u8 *)arg0, 0, 0x48, 0);
  workCheck = *((struct EffectWork * volatile *)((u8 *)arg0 + 0x3C));
  if (workCheck == NULL)
  {
    goto fail;
  }
  *((u32 *)((u8 *)sprite + 0x1C)) = *(u8 *)((u8 *)arg0 + 0x6C) + 2;
  work = arg0->work;
  animState = (u8 *)work + 0x34;
  installUpdateHandler((u8 *)arg0, (u8 *)work, (void *)updateScriptedEffectObject);
  zero = 0;
  work->kind = 0x27;
  kindIndex = findKindIndex(0x27);
  work->slot = kindIndex;
  if (((s32)(kindIndex << 16)) < 0)
  {
    goto fail;
  }
  work->worldX = arg0->worldX;
  work->worldY = arg0->worldY;
  statePtr = (u8 *)(&gMainWorkspace);
  globalAddr = statePtr + 0x1870;
  otherPtr = *(u8 **)((u8 *)arg0 + 0x28);
  if (otherPtr != *(u8 **)globalAddr)
  {
    attrs = *(u16 **)(otherPtr + 0x38);
    *(u16 *)sprite = attrs[0];
    otherPtr2 = *((u8 * volatile *)((u8 *)arg0 + 0x28));
    attrs = *(u16 **)(otherPtr2 + 0x38);
    *(u16 *)((u8 *)sprite + 2) = attrs[1];
  }
  initSpriteGraphics(sprite, animState, (s32)((u8 *)gSpriteAnimDataTable + (work->kind * 0xC)));
  setAnimationFrame(sprite, animState, 0x13, 0);
  animTable = D_080CFAA0;
  work->gfx = allocEffectPart();
  if (work->gfx != NULL)
  {
    goto main;
  }
fail:
  sub_080C31E0((u8 *)arg0, *(void **)((u8 *)arg0 + 0x24));
  goto end;
main:
  work->gfx->kind = 1;
  work->gfx->layer = 8;
  work->gfx->priority = 1;
  work->gfx->gfxIndex = *(u16 *)((gfxTbl = (u8 *)gSpriteKindTable) + (work->kind * 5) * 4);
  work->gfx->anim0 = animTable[0];
  work->gfx->anim1 = animTable[1];
  work->gfx->anim2 = animTable[2];
  work->gfx->anim3 = animTable[3];
  work->gfx->palette = *(u16 *)(gfxTbl + (work->kind * 5) * 4 + 4);
  work->gfx->object = (u32)sprite;
  *((u8 *)arg0 + 0x70) = (u8)zero;
  camera = (u8 *)&gCameraState;
  workspace = (u8 *)&gMainWorkspace + 0x18A8;
  scrollIdx = ((u32)*workspace + 1) * 0x40;
  scrollX = camera + 0x1278;
  *(u32 *)((u8 *)sprite + 0x14) = *(u32 *)((u8 *)work + 0x08) - ((*(u32 *)(scrollX + scrollIdx) + 0x8000) & 0xFFFF0000);
  scrollIdx = ((u32)*workspace + 1) * 0x40;
  scrollY = camera + 0x127C;
  *(u32 *)((u8 *)sprite + 0x18) = *(u32 *)((u8 *)work + 0x0C) - ((*(u32 *)(scrollY + scrollIdx) + 0xFFFF8000) & 0xFFFF0000);
  arg0->flags |= 0x1000;
  scriptBytePtr = (u8 *)((u32)(2 * arg0->index) + (u32)arg0) + 0x19;
  *scriptBytePtr = (u8)zero;
  scriptOps = gScriptCmdCallbackTable;
  scriptPtr = (u8 *)arg0 + 0x18;
  startScriptStep(scriptPtr, (u8 *)arg0 + 0x22, *scriptOps);
  scriptBytePtr = (u8 *)((u32)(2 * arg0->index) + (u32)arg0) + 0x19;
  *scriptBytePtr = (u8)(*scriptBytePtr + 1);
  scriptPtr += (u32)(2 * arg0->index);
  opcode = *scriptPtr;
  handler = ((void **)(*((void **)((u8 *)arg0 + 0x14))))[opcode];
  sub_080C31E0((u8 *)arg0, handler);
end:
  ;
}
