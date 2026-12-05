extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern s32 findKindIndex(void);
extern void initSpriteGraphics(void *, void *, void *);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C31E0(void *, s32);
extern void startScriptStep(void *, void *, s32);
struct S_02025FF0 { u8 _0[0x18C2]; u16 palette; };
extern struct S_02025FF0 gMainWorkspace;
extern u32 gScriptCmdCallbackTable;
struct Entity {
  u8 _0[2]; u16 flags; u8 _1[0x14 - 4]; u32 stepHandlers; u8 _2[0x22 - 0x18];
  s16 stepIndex; u32 failHandler; u8 _3[0x38 - 0x28]; u32 sprite; u32 motion;
  u8 _4[0x4C - 0x40]; u32 posX; u8 _5[0x5C - 0x50]; u32 posY;
};
struct Sprite { u16 attrs; u16 flags; u8 _0[0x1C - 4]; u32 kind; };
struct Motion {
  u8 _0[8]; u32 x; u32 y; u8 _1[0x14 - 0x10]; u32 base;
  u8 _2[0x1C - 0x18]; s16 spriteIndex; u8 _3[0x22 - 0x1E]; s16 spriteBase;
};

/*
 * Spawns and initializes a companion entity's sprite: allocates the object
 * and work buffer, sets its kind-based graphics, copies the entity's world
 * position, then starts the entity's script at its first step handler.
 */
void spawnCompanionSprite(struct Entity *entity)
{
  struct Sprite *sprite;
  struct Motion *motion;
  u8 *animState;
  s32 kindIndex;
  u8 *scriptSteps;
  u32 stepHandler;
  s16 stepIndex;
  u16 *words;
  u16 *stepEntry;
  sprite = (struct Sprite *) allocSpriteObject();
  if (sprite == NULL) goto Lend;
  entity->sprite = (u32) sprite;
  allocWorkSlot(entity, 0, 0x48, 0);
  if (entity->motion == 0) goto Lend;
  sprite->kind = 0x8000000B;
  motion = (struct Motion *) entity->motion;
  animState = ((u8 *) motion) + 0x34;
  motion->spriteIndex = 0x4C;
  kindIndex = findKindIndex();
  motion->spriteBase = (s16) kindIndex;
  if (((s32) (((u32) kindIndex) << 16)) >= 0) goto Lcont;
Lend:
  sub_080C31E0(entity, entity->failHandler);
  return;
Lcont:
  kindIndex = motion->spriteBase;
  kindIndex <<= 6;
  kindIndex += 0x200;
  kindIndex &= 0xFC0;
  sprite->attrs = kindIndex;
  sprite->attrs = sprite->attrs | gMainWorkspace.palette;
  motion->x = entity->posX;
  motion->y = entity->posY;
  motion->base = 0xFFFF8000;
  sprite->flags = sprite->flags | 0x400;
  initSpriteGraphics(sprite, animState, (void *)(0x080CD400 + (u32)motion->spriteIndex * 12));
  setAnimationFrame(sprite, animState, 0x0D, 0);
  entity->flags = entity->flags | 0x1000;
  stepIndex = entity->stepIndex;
  words = (u16 *)entity;
  ((u8 *)(&words[stepIndex]))[0x19] = 0;
  {
    u32 *scriptTable = &gScriptCmdCallbackTable;
    scriptSteps = ((u8 *)entity) + 0x18;
    startScriptStep(scriptSteps, ((u8 *)entity) + 0x22, *scriptTable);
  }
  stepIndex = entity->stepIndex;
  words = (u16 *)entity;
  ((u8 *)(&words[stepIndex]))[0x19] = ((u8 *)(&words[stepIndex]))[0x19] + 1;
  stepIndex = entity->stepIndex;
  words = (u16 *)scriptSteps;
  stepEntry = &words[stepIndex];
  stepHandler = *((u32 *)(((u8 *)entity->stepHandlers) + (((u8 *)stepEntry)[0] * 4)));
  sub_080C31E0(entity, stepHandler);
}
