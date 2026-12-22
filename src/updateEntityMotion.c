struct S_02025FF0
{
  u8 _0x000[0x10];
  s32 flags10;
  u8 _0x014[0x14ED - 0x14];
  u8 state14ED;
  u8 _0x14EE[0x173A - 0x14EE];
  u8 state173A;
  u8 _0x173B[0x18C2 - 0x173B];
  u16 gfxFlag;
};
extern struct S_02025FF0 gMainWorkspace;
s32 applyAreaSpecialBehavior(void *, void *, void *);
void stepDelayTimer(void *, void *);
void cullOffscreenEntity(void *, void *);
void sub_080C31E0(void *, s32);
/* Advances the entity's motion by its scripted velocity, syncs its sprite,
 * then either keeps it running or hands control back to the script state when
 * the motion routine, the room change or the state flags say so. */
/**
 * Per-frame entity update: applies the area's special behavior, integrates the scripted velocity into
 * the sprite position, syncs the sprite graphic and ticks the delay timer; when the timer expires, the
 * room changes or the area state flags say so, control returns to the entity's script callback,
 * otherwise the entity is culled once off screen.
 */
void updateEntityMotion(void *actor)
{
  void *child;
  void *motion;
  void *sprite;
  child = *((void **) (((s8 *) actor) + 0x6C));
  motion = ((s8 *) child) + 4;
  sprite = *((void **) (((s8 *) actor) + 0x38));
  if (((applyAreaSpecialBehavior(actor, sprite, motion) > 0) || ((*((s32 *) (((s8 *) sprite) + 0x14)) = (*((s32 *) (((s8 *) sprite) + 0x14))) + (*((s32 *) (((s8 *) motion) + 8))), *((s32 *) (((s8 *) sprite) + 0x18)) = (*((s32 *) (((s8 *) sprite) + 0x18))) + (*((s32 *) (((s8 *) motion) + 0xC))), *((u16 *) sprite) = gMainWorkspace.gfxFlag, stepDelayTimer(((s8 *) child) + 0x20, sprite), gMainWorkspace.state173A == 0x1C))) || ((gMainWorkspace.state14ED == 0) && (gMainWorkspace.flags10 != 0)))
  {
 do { sub_080C31E0(actor, *((s32 *) (((s8 *) actor) + 0x24))); } while (0);
  }
  else
  {
    cullOffscreenEntity(actor, sprite);
  }
}
