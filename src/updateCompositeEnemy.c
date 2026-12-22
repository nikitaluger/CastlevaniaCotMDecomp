/* Per-frame update for a multi-part (composite) enemy: refresh each sprite
 * part's display state, upload pending part graphics, then either run the death
 * sequence (state + 1) or perform the per-part hit/collision checks. */
extern void sub_08097F88(s32, void *, void *, void *); /* update one render part */
extern void uploadPendingSpriteGraphic(void *, void *);              /* upload part graphics */
extern void updateActorWorldPosition(void *);                      /* final actor position/score update */
extern void setGameStatusBit(s32);                         /* play sound */
extern s32 updateObjectDisplayState(void *, void *);   /* apply part display state */
extern void sub_0809C618(s32, void *, void *);         /* register part collision */
extern void applyAngleSpawnOffset(void *, void *, void *, void *, s32); /* collision query */
extern void syncLinkedEntities(void *, void *, void *, void *);      /* collision query */
extern void sub_0809C490(void *, void *, void *, void *);      /* collision query */
extern void updatePaletteBlocks(s32, void *);                 /* set sprite flags */
extern void sub_08013C8C(void *, void *);              /* finish part update */
extern void sub_080C31E0(void *, void *);              /* indirect call */
extern void invokeScriptStep(void *, void *, s32);         /* indirect call */
extern u32 gCompositeStateHandlers[];

struct Entity
{
  u8 _0[0x22];
  s16 stateIndex;   /* 0x22: state stack index */
};

void updateCompositeEnemy(u8 *entity)
{
  struct Entity *self = (struct Entity *) entity;
  u8 *sprite = *((u8 **) (entity + 0x38));
  u8 *work = *((u8 **) (entity + 0x3C));      /* composite work block */
  u8 *gfxInit = work + 0x34;
  u8 *parts = work + 0x48;                    /* parts 2/3 and the sub-object */
  int zero;
  s32 zero32;
  u16 spriteAttrs;
  spriteAttrs = ((*((u16 *) sprite)) & 0xFFF) | (((*((u16 *) (work + 0x22))) + 8) << 12);
  zero32 = 0;
  *((u16 *) sprite) = spriteAttrs | zero32;
  sub_08097F88(zero = 0, sprite, work, *((void **) (work + 0x28)));
  sub_08097F88(1, sprite, work, *((void **) ((*((u8 **) ((*((u8 **) (parts + 8))) + 0x3C))) + 0x28)));
  sub_08097F88(1, sprite, work, *((void **) (work + 0x48)));
  sub_08097F88(2, sprite, work, *((void **) (parts + 4)));
  uploadPendingSpriteGraphic(entity, *((void **) (work + 0x28)));
  uploadPendingSpriteGraphic(entity, *((void **) ((*((u8 **) ((*((u8 **) (parts + 8))) + 0x3C))) + 0x28)));
  uploadPendingSpriteGraphic(entity, *((void **) (work + 0x48)));
  uploadPendingSpriteGraphic(entity, *((void **) (parts + 4)));
  if ((*((u16 *) (work + zero))) & 1)
  {
    void **timerCallback;
    u8 *stepData;
    s32 stepOffset;
    u8 stateId;
    u8 *subObjectWork;
    updateActorWorldPosition(entity);
    setGameStatusBit(0xB3);
    *((u8 *) ((*((u8 **) (work + 0x28))) + 1)) = zero32;
    *((u8 *) ((*((u8 **) (work + 0x48))) + 1)) = zero32;
    *((u8 *) ((*((u8 **) (parts + 4))) + 1)) = zero32;
    subObjectWork = *((u8 **) ((*((u8 **) (parts + 8))) + 0x3C));
    *((u8 *) ((*((u8 **) (subObjectWork + 0x28))) + 1)) = zero32;
    stepOffset = self->stateIndex * 2;
    *((u8 *) ((((u32) stepOffset) + ((u32) self)) + 0x19)) = zero32;
    timerCallback = (void **) MAIN_OBJ_TIMER_CALLBACK_TABLE;
    stepData = entity;
    stepData += 0x18;
    invokeScriptStep(stepData, entity + 0x22, (s32) (*timerCallback));
    stepOffset = self->stateIndex * 2;
    *((u8 *) ((((u32) stepOffset) + ((u32) self)) + 0x19)) = (*((u8 *) ((((u32) stepOffset) + ((u32) self)) + 0x19))) + 1;
    stepOffset = self->stateIndex * 2;
    stepData += stepOffset;
    stateId = *stepData;
    sub_080C31E0(entity, *((void **) ((stateId * 4) + (*((u32 *) (entity + 0x14))))));
    return;
  }
  if (updateObjectDisplayState(sprite, work) == zero)
  {
    s32 stepOffset;
    u8 *stepData;
    u8 stateId;
    *((void **) (entity + 0x14)) = (void *) gCompositeStateHandlers;
    self->stateIndex = self->stateIndex + 1;
    stepOffset = self->stateIndex * 2;
    *((u8 *) ((((u32) stepOffset) + ((u32) self)) + 0x19)) = (*((u8 *) ((((u32) stepOffset) + ((u32) self)) + 0x19))) + 1;
    stepOffset = self->stateIndex * 2;
    stepData = entity;
    stepData += 0x18;
    stepData += stepOffset;
    stateId = *stepData;
    sub_080C31E0(entity, *((void **) ((stateId * 4) + (*((u32 *) (entity + 0x14))))));
    self->stateIndex = self->stateIndex - 1;
  }
  sub_0809C618(zero, gfxInit, *((void **) (work + 0x28)));
  sub_0809C618(1, gfxInit, *((void **) (work + 0x48)));
  sub_0809C618(2, gfxInit, *((void **) (parts + 4)));
  applyAngleSpawnOffset(*((void **) (parts + 8)), sprite, work, gfxInit, *((u16 *) (parts + 0x24)));
  syncLinkedEntities(work + 0x54, sprite, work, gfxInit);
  sub_0809C490(*((void **) (parts + 0x14)), sprite, work, gfxInit);
  updatePaletteBlocks(3, sprite);
  sub_08013C8C(entity, sprite);
}
