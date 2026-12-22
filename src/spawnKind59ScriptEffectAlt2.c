struct GlobalState { u8 _0[0x18C2]; u16 gfxFlags; };
extern struct GlobalState gMainWorkspace;
struct EffectPart { u8 _0, f1, f2, f3; u16 f4, f6, f8, fA, fC, fE; u32 sprite; };
struct HostObject {
    u8 _0[8]; u32 spawnX, spawnY; u8 _10[0xC]; u16 kindId; u8 _1E[4]; s16 animIndex; u8 _24[4];
    struct EffectPart *part; u8 _2C[0x1C]; u32 f48;
};
struct SpriteHeader { u16 attr0; u16 attr1; u16 attr2; u16 affine; };
struct GfxEntry { u8 _0[0xC]; u16 fC; u16 fE; u8 _10[0x18]; };
extern struct GfxEntry gEffectGfxTable[];
extern u16 D_08101CD4[];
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
inline int addOffset(s32 ptr, int off) { return ptr + off; }

/**
 * Spawns the alternate kind-0x59 scripted effect on an actor: allocates its
 * sprite object and work slot, initialises the animation from the shared gfx
 * tables, installs the per-frame update handler, attaches an effect
 * sub-object, then starts the actor's script command and dispatches its handler.
 */
void spawnKind59ScriptEffectAlt2(u8 *actor)
{
  s32 sprite; s32 spriteCopy; struct HostObject *work; u8 *animState; u8 zero; u32 kindIndex; u16 *layerAttrs; u8 *scriptPtr; void **cmdTable; u8 *scriptStep;
  struct EffectPart *part;
  sprite = (s32) allocSpriteObject();
  if (sprite == 0) goto fail;
  *((u32 *) (actor + 0x38)) = sprite;
  allocWorkSlot(actor, 0, 0x48, 0);
  if ((*((u32 *) (actor + 0x3C))) == 0) goto fail;
  *((u32 *) addOffset(sprite, 0x1C)) = 0x8000000A;
  work = (struct HostObject *) (*((u8 **) (actor + 0x3C)));
  animState = ((u8 *) work) + 0x34;
  installUpdateHandler(actor, (u8 *) work, updateActorEffectSubObject);
  zero = 0;
  work->kindId = 0x59;
  work->spawnX = *((u32 *) (actor + 0x4C));
  work->spawnY = *((u32 *) (actor + 0x5C));
  kindIndex = findKindIndex(0x59);
  work->animIndex = kindIndex;
  if ((s16) kindIndex < 0) goto fail;
  kindIndex = work->animIndex;
  kindIndex = kindIndex << 6;
  kindIndex = kindIndex + 0x200;
  kindIndex &= 0xFC0;
  spriteCopy = sprite;
  *((u16 *) sprite) = kindIndex;
  *((u16 *) sprite) |= gMainWorkspace.gfxFlags;
  initSpriteGraphics((void *) spriteCopy, animState, addOffset((*((s16 *) (((u8 *) work) + 0x1C))) * 0xC, 0x080CD400));
  setAnimationFrame((void *) spriteCopy, animState, 4, 0);
  *((u8 *) (actor + 0x8C)) = 2;
  ((struct SpriteHeader *) sprite)->attr2 = 0x400;
  ((struct SpriteHeader *) sprite)->affine = 0x80;
  layerAttrs = D_08101CD4;
  work->part = (struct EffectPart *) allocEffectPart();
  if (work->part != NULL) goto cont;
  fail:
  sub_080C31E0(actor, *((void **) (actor + 0x24)));
  gMainWorkspace.gfxFlags += 0; /* inert statement kept for register allocation */
  return;
  cont:
  work->part->f1 = zero;
  work->part->f2 = 8;
  work->part->f3 = 1;
  work->part->f4 = gEffectGfxTable[*((s16 *) (((u8 *) work) + 0x1C))].fC;
  work->part->f6 = layerAttrs[0];
  work->part->f8 = layerAttrs[1];
  work->part->fA = layerAttrs[2];
  work->part->fC = layerAttrs[3];
  work->part->fE = gEffectGfxTable[*((s16 *) (((u8 *) work) + 0x1C))].fE;
  work->part->sprite = (u32) spriteCopy;
  *((u16 *) (actor + 2)) |= 0x1000;
  *((u8 *) addOffset(addOffset(((u32) (*((s16 *) (actor + 0x22)))) * 2, (u32) actor), 0x19)) = zero;
  cmdTable = &gScriptCallbackTable;
  scriptPtr = actor;
  scriptPtr += 0x18;
  invokeScriptStep(scriptPtr, actor + 0x22, (s32) (*cmdTable));
  *((u8 *) addOffset(addOffset(((u32) (*((s16 *) (actor + 0x22)))) * 2, (u32) actor), 0x19)) += 1;
  scriptStep = scriptPtr + (((u32) (*((s16 *) (actor + 0x22)))) * 2);
  sub_080C31E0(actor, *((void **) ((*((u8 **) (actor + 0x14))) + ((*((u8 *) scriptStep)) * 4))));
}
