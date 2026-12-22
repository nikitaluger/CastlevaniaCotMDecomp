struct S_02025FF0
{
  u8 _0x000[0x1C];
  s32 field1C;
};
extern struct S_02025FF0 gMainWorkspace;
void stepDelayTimer(void *, void *);
void setSpriteScreenPosition(void *, void *);
void spawnKind2CEntity(void *, s32, s32, s32);
void invokeScriptStep(void *, void *, s32);

/*
 * Applies gravity to the actor's motion, moves it by velocity, and when it
 * falls past the floor threshold spawns a child effect, sets the main workspace
 * state to 2, clears the current script step byte, and advances the script.
 * Always ticks the delay timer and updates the sprite screen position.
 */
void actorStep_ApplyGravityMoveAndLand(void *self)
{
  void *motion;
  void *pos;
  s8 *yField;
  void *sprite;
  s32 newY;
  s32 *handlerTable;

  motion = *((void **) (((s8 *) self) + 0x6C));
  pos = ((s8 *) motion) + 4;
  sprite = *((void **) (((s8 *) self) + 0x38));
  yField = ((s8 *) pos) + 4;
  *((s32 *) (((s8 *) pos) + 0xC)) = (*((s32 *) (((s8 *) pos) + 0xC))) + 0x1000;
  *((s32 *) (((s8 *) motion) + 4)) = (*((s32 *) (((s8 *) motion) + 4))) + (*((s32 *) (((s8 *) pos) + 8)));
  newY = (*((s32 *) yField)) + (*((s32 *) (((s8 *) pos) + 0xC)));
  *((s32 *) (((s8 *) pos) + 4)) = newY;
  if (newY > 0x7FFFFF)
  {
    spawnKind2CEntity(self, 0x20000004, *((s32 *) (((s8 *) motion) + 4)), newY);
    gMainWorkspace.field1C = 2;
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) self) + 0x22))) * 2) + self)) + 0x19)) = 0;
    handlerTable = (s32 *)0x08671BB0;
    invokeScriptStep(((s8 *) self) + 0x18, ((s8 *) self) + 0x22, *handlerTable);
  }
  stepDelayTimer(((s8 *) motion) + 0x20, sprite);
  setSpriteScreenPosition(sprite, pos);
}
