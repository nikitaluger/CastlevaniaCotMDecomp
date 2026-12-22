extern void allocWorkSlot(void *, s32, s32, s32);
extern void *allocSpriteObject(void);
extern s64 scaleByRandom(s32);
extern void initSpriteGraphics(void *, void *, void *);
extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 findKindIndex(s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
struct S_02025FF0 { u8 _0[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;
extern u8 gSpriteAnimDataTable[];

/*
 * Spawns and initializes the kind-0x59 child sprite of an entity: allocates
 * the sprite and its work state, programs its animation from the sprite table,
 * then dispatches the entity's current script step.
 */
void spawnEntitySpriteKind59(void *entity)
{
  void *sprite;
  void *workState;
  void *gfxState;
  s32 gfxSlot;
  u8 *stepStream;
  void **callbackTable;
  s32 *stepHandlers;
  u8 *stepData;

  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    sub_080C31E0(entity, *((s32 *)(((char *) entity) + 0x24)));
    return;
  }
  *((void **)(((char *) entity) + 0x38)) = sprite;
  allocWorkSlot(entity, 0, 0x48, 0);
  if ((*((vu32 *)(((char *) entity) + 0x3C))) == 0)
  {
    sub_080C31E0(entity, *((s32 *)(((char *) entity) + 0x24)));
    return;
  }
  *((s32 *)(((char *) sprite) + 0x1C)) = 0x80000009;
  workState = *((void **)(((char *) entity) + 0x3C));
  gfxState = ((char *) workState) + 0x34;
  *((s16 *)(((char *) workState) + 0x1C)) = 0x59;
  *((s32 *)(((char *) workState) + 0x08)) = *((s32 *)(((char *) entity) + 0x4C));
  *((s32 *)(((char *) workState) + 0x0C)) = *((s32 *)(((char *) entity) + 0x5C));
  gfxSlot = findKindIndex(0x59);
  *((s16 *)(((char *) workState) + 0x22)) = (s16) gfxSlot;
  if (((s32) (((u32) gfxSlot) << 16)) < 0)
  {
    sub_080C31E0(entity, *((s32 *)(((char *) entity) + 0x24)));
    return;
  }
  gfxSlot = *((s16 *)(((char *) workState) + 0x22));
  gfxSlot <<= 6;
  gfxSlot += 0x200;
  gfxSlot &= 0xFC0;
  *((u16 *) sprite) = (u16) gfxSlot;
  *((u16 *) sprite) = (u16) (gfxSlot | (&gMainWorkspace)->w);
  initSpriteGraphics(sprite, gfxState, (void *) ((((s32) (*((s16 *) (((char *) workState) + 0x1C)))) * 0xC) + 0x080CD400));
  setAnimationFrame(sprite, gfxState, 0x28, 0);
  *((s32 *)(((char *) entity) + 0x6C)) = (s32) scaleByRandom(0x5B0) + 0xB60;
  *((u16 *)(((char *) entity) + 0x02)) |= 0x1000;
  {
    u8 *stepState = (u8 *) ((((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2) + ((u32) entity));
    stepState[0x19] = 0;
  }
  callbackTable = (void **) 0x08671BB0;
  stepStream = ((char *) entity) + 0x18;
  invokeScriptStep(stepStream, ((char *) entity) + 0x22, (s32) (*callbackTable));
  {
    u8 *stepState = (u8 *) ((((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2) + ((u32) entity));
    stepState[0x19] = stepState[0x19] + 1;
  }
  stepData = stepStream + (((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2);
  {
    u8 stepByte = *stepData;
    stepHandlers = *((s32 **) (((char *) entity) + 0x14));
    sub_080C31E0(entity, stepHandlers[stepByte]);
  }
}
