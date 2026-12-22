struct S_02025FF0 { u8 _0[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;
struct E { u8 _0; u8 f1; u8 f2; u8 f3; u16 f4; u16 f6; u16 f8; u16 fA; u16 fC; u16 fE; u32 f10; };
struct P {
  u8 _0[8]; u32 f8; u32 fC; u32 f10; u32 f14; u32 f18; s16 f1C; u8 _1E[4]; s16 f22; u8 _24[4];
  struct E *f28; u8 _2C[8]; u16 a34; u16 a36; u16 a38; u16 a3A;
};
struct Sarg {
  u16 f0; u16 f2; u8 _4[0x14-0x4]; void *f14; u8 f18; u8 f19; u8 _1A[0x22-0x1A];
  s16 f22; void *f24; u8 _28[0x38-0x28]; void *f38; void * volatile f3C;
  u8 _40[0x4C-0x40]; u32 f4C; u8 _50[0x1C]; u32 f6C;
};
struct BD { u8 _0[4]; u16 f4; u16 f6; u16 f8; u16 fA; u8 _C[0x1C]; };
extern struct BD gEffectGfxTable[];
extern u16 gPoseAttrs[];
extern void *gScriptCallbackTable;
extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern void installUpdateHandler(void *, void *, void *);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(void *, void *, s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void *allocEffectPart(void);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern void updateActorEffectSubObject(void);

/**
 * Initializes an actor's effect sub-object: allocates a sprite object and a work slot, installs
 * updateActorEffectSubObject as the slot's update handler, and fills in its animation/graphics
 * descriptor from gEffectGfxTable and gPoseAttrs. It then allocates the effect part, clears the
 * current script step's action byte and dispatches and re-syncs the script step; on any allocation
 * failure it tears the effect down through sub_080C31E0.
 */
void setupActorEffectSubObject(struct Sarg *effect)
{
  struct P *slotAlias;
  s32 sprite;
  struct P *slot;
  u8 *animState;
  u8 *poseAttrs;
  u32 value;
  u8 *poseAttrs2;
  u8 *scriptPtr;
  void **callbackTable;
  u8 *scriptStep;
  u32 enabled;
  sprite = (s32) allocSpriteObject();
  if (sprite == 0)
  {
    goto fail;
  }
  effect->f38 = (void *) sprite;
  allocWorkSlot(effect, 0, 0x48, 0);
  if (effect->f3C == ((void *) 0))
  {
    goto fail;
  }
  *((u32 *) (sprite + 0x1C)) = 0x80000009;
  slot = (struct P *) effect->f3C;
  animState = ((u8 *) slot) + 0x34;
  installUpdateHandler(effect, (u8 *) slot, updateActorEffectSubObject);
  slot->f1C = 0x54;
  enabled = 1;
  slot->f18 = enabled;
  slot->f10 = (effect->f6C * 9) << 15;
  slot->f14 = 0x14000;
  value = findKindIndex(0x54);
  slot->f22 = value;
  if (((s16) value) < 0)
  {
    goto fail;
  }
  value = slot->f22;
  value = value << 6;
  value = value + 0x200;
  slotAlias = slot;
  value &= 0xFC0;
  *((u16 *) sprite) = value;
  *((u16 *) sprite) |= gMainWorkspace.w;
  initSpriteGraphics((void *) sprite, animState, (slot->f1C * 0xC) + ((u32) 0x080CD400));
  setAnimationFrame((void *) sprite, animState, 6, 0);
  poseAttrs = (u8 *) gPoseAttrs;
  slot->f28 = allocEffectPart();
  if (slot->f28 == ((void *) 0))
  {
    goto fail;
  }
  goto ok;
  fail:
  sub_080C31E0(effect, effect->f24);

  gMainWorkspace.w += 0;
  return;
  ok:
  slot->f28->f1 = enabled;

  slot->f28->f2 = 8;
  slot->f28->f3 = enabled;
  slot->f28->f4 = gEffectGfxTable[slot->f1C].f8;
  slot->f28->f6 = *((u16 *) poseAttrs);
  slot->f28->f8 = *((u16 *) (poseAttrs + 2));
  poseAttrs2 = poseAttrs;
  slot->f28->fA = *((u16 *) (poseAttrs + 4));
  slot->f28->fC = *((u16 *) (poseAttrs2 + 6));
  slot->f28->fE = gEffectGfxTable[slot->f1C].fA;
  slotAlias->f28->f10 = (void *) sprite;
  effect->f2 |= 0x1000;
  {
    s16 idx = effect->f22;
    *((u8 *) (((((u32) idx) * 2) + ((u32) effect)) + 0x19)) = 0;
  }
  callbackTable = &gScriptCallbackTable;
  scriptPtr = ((u8 *) effect) + 0x18;
  invokeScriptStep(scriptPtr, ((u8 *) effect) + 0x22, (s32) (*callbackTable));
  {
    s16 idx_2 = effect->f22;
    *((u8 *) (((((u32) idx_2) * 2) + ((u32) effect)) + 0x19)) += 1;
    idx_2 = effect->f22;
    scriptStep = scriptPtr + (((u32) idx_2) * 2);
    sub_080C31E0(effect, *((void **) (effect->f14 + ((*scriptStep) * 4))));
  }
}
