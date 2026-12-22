extern void allocWorkSlot(void *, s32, s32, s32);
extern void *allocSpriteObject(void);
extern void initSpriteGraphics(void *, void *, void *);
extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 findKindIndex(s16);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void computePosePlacementOffset(void *, void *);
extern s64 scaleByRandom(s32);
struct MainWorkspaceGfx
{
  u8 _0[0x18C2];
  u16 gfxFlags;
};
extern struct MainWorkspaceGfx gMainWorkspace;
extern u8 gSpriteAnimDataTable[];

/*
 * Spawns the kind-0x5F child sprite of a script-driven entity: allocates the
 * sprite and its work state, resolves the animation slot and graphics, gives
 * the sprite a random lifetime, then dispatches the current script step.
 */
void spawnEntitySpriteKind5F(void *entity)
{
  void *sprite;
  void *work;
  void *animTrack;
  s32 animSlot;
  u8 *stepStream;
  u32 *callbackTable;
  s32 *handlerTable;
  u8 *stepData;
  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    sub_080C31E0(entity, *((s32 *) (((char *) entity) + 0x24)));
    return;
  }
  *((void **) (((char *) entity) + 0x38)) = sprite;
  allocWorkSlot(entity, 0, KIND5F_WORK_SLOT_SIZE, 0);
  if ((*((vu32 *) (((char *) entity) + 0x3C))) == 0)
  {
    sub_080C31E0(entity, *((s32 *) (((char *) entity) + 0x24)));
    return;
  }
  *((s32 *) (((char *) sprite) + 0x1C)) = KIND5F_SPRITE_GFX_ID;
  work = *((void **) (((char *) entity) + 0x3C));
  animTrack = ((char *) work) + 0x34;
  *((s16 *) (((char *) work) + 0x1C)) = KIND5F_SPRITE_KIND;
  computePosePlacementOffset(entity, work);
  animSlot = findKindIndex(*((s16 *) (((char *) work) + 0x1C)));
  *((s16 *) (((char *) work) + 0x22)) = (s16) animSlot;
  if (((s32) (((u32) animSlot) << 16)) < 0)
  {
    sub_080C31E0(entity, *((s32 *) (((char *) entity) + 0x24)));
    return;
  }
  animSlot = *((s16 *) (((char *) work) + 0x22));
  animSlot <<= 6;
  animSlot += 0x200;
  animSlot &= 0xFC0;
  *((u16 *) sprite) = (u16) animSlot;
  *((u16 *) sprite) = (u16) (animSlot | (&gMainWorkspace)->gfxFlags);
  initSpriteGraphics(sprite, animTrack, (void *) ((((s32) (*((s16 *) (((char *) work) + 0x1C)))) * KIND5F_ANIM_TABLE_STRIDE) + SPRITE_ANIM_TABLE_BASE));
  setAnimationFrame(sprite, animTrack, KIND5F_ANIM_FRAME, 0);
  *((s32 *) (((char *) entity) + 0x4C)) = (s32) scaleByRandom(KIND5F_LIFETIME_SCALE) + KIND5F_LIFETIME_BASE;
  *((u16 *) (((char *) entity) + 0x02)) |= KIND5F_READY_FLAG;
  {
    u8 *p = (u8 *) ((((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2) + ((u32) entity));
    p[0x19] = 0;
  }
  callbackTable = (u32 *) MAIN_OBJ_TIMER_CALLBACK_TABLE;
  stepStream = ((char *) entity) + 0x18;
  invokeScriptStep(stepStream, ((char *) entity) + 0x22, (s32) (*callbackTable));
  {
    u8 *p = (u8 *) ((((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2) + ((u32) entity));
    p[0x19] = p[0x19] + 1;
  }
  stepData = stepStream + (((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2);
  {
    u8 stepByte = *stepData;
    handlerTable = *((s32 **) (((char *) entity) + 0x14));
    sub_080C31E0(entity, handlerTable[stepByte]);
  }
}
