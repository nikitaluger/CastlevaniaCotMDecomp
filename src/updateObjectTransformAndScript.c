struct ScriptedEntity
{
  u8 _0x00[0x14];
  u32 scriptTable;   /* +0x14: command table of the current script */
  u8 _0x18[0x0A];
  s16 stepIndex;     /* +0x22: current script step */
  u32 pendingCallback; /* +0x24 */
  u8 _0x28[0x10];
  u32 sprite;        /* +0x38 */
  u32 work;          /* +0x3C: motion/display work object */
  u8 _0x40[0x0C];
  u32 x;             /* +0x4C: world X */
  u8 _0x50[0x0C];
  u32 y;             /* +0x5C: world Y */
  u8 _0x60[0x0C];
  u32 vx;            /* +0x6C: horizontal velocity */
};
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void setSpriteFlipForDirection(void *);
void sub_080C31E0(void *, void *);

/**
 * Copies the entity's position and velocity into its work object, flips the
 * sprite to the facing direction and runs the display state. If the display
 * state does not consume the frame, advances the script step, runs its command
 * handler and rewinds the step; finally syncs the sprite with the camera.
 */
void updateObjectTransformAndScript(struct ScriptedEntity *actor)
{
  int value;
  int offset;
  struct ScriptedEntity *self;
  void *sprite = (void *) actor->sprite;
  void *work = (void *) actor->work;
  *((u32 *) (((u8 *) work) + 0x08)) = actor->x;
  self = actor;
  *((u32 *) (((u8 *) work) + 0x0C)) = self->y;
  offset = self->vx;
  *((u32 *) (((u8 *) work) + 0x10)) = offset;
  setSpriteFlipForDirection(sprite);
  if (updateObjectDisplayState(sprite, work) == 0)
  {
    self->scriptTable = 0x0866FDC8;
    self->stepIndex += 1;
    *((u8 *) ((((u8 *) self) + (self->stepIndex * 2)) + 0x19)) += 1;
    value = 0x18;
    offset = self->stepIndex;
    offset = offset * 2;
    sub_080C31E0(self, *((void **) ((((u32) (*((u8 *) ((((u8 *) self) + value) + offset)))) * 4) + self->scriptTable)));
    self->stepIndex -= 1;
  }
  syncSpriteToWorldPosition(self, sprite);
}
