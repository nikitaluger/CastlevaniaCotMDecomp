extern void sub_080C050C(s32);
extern void sub_080C31E8(void *, void *, s32, s32);
struct S_02025FF0_90408
{
  u8 _0[0x1848];
  u32 flags;
};
extern struct S_02025FF0_90408 gMainWorkspace;

/* Counts down the effect's animation timer; on expiry clears its state, sets
 * up the four halfword animation parameters, plays sound 0x1BE and resets the
 * step byte before running script command 1. */
/**
 * Counts down the entity's animation timer, like updateAnimationTimer. On expiry it writes the
 * alternate animation parameters (4, 10, 0, -10), plays sound 0x1BE, and runs script command 1 through
 * the gScriptStepCallbacks table.
 */
void updateAnimationTimerStep1(void *entity)
{
  u8 *entityBase = entity;
  u8 *animState = *((u8 **) (entityBase + 0x3C));
  s32 animTimer;
  u8 zeroValue;
  u16 negTen = 0xFFF6;
  if (animState)
  {
    animTimer = (*((u16 *) (animState + 0x18))) - 1;
    zeroValue = 0;
    *((u16 *) (animState + 0x18)) = animTimer;
  }
  else
  {
    animTimer = (*((u16 *) (animState + 0x18))) - 1;
    zeroValue = 0;
    *((u16 *) (animState + 0x18)) = animTimer;
  }
  if ((animTimer << 0x10) < 0)
  {
    *((u16 *) (animState + 0x16)) = zeroValue;
    gMainWorkspace.flags = gMainWorkspace.flags & 0xB281FFFF;
    *((u16 *) ((*((u8 * volatile *) (animState + 4))) + 6)) = 4;
    *((u16 *) ((*((u8 * volatile *) (animState + 4))) + 8)) = 0xA;
    *((u16 *) ((*((u8 * volatile *) (animState + 4))) + 0xA)) = zeroValue;
    *((u16 *) ((*((u8 * volatile *) (animState + 4))) + 0xC)) = negTen;
    sub_080C050C(0xDF << 1);
    *((u8 *) (((*((s16 *) (entityBase + 0x22))) * 2) + entityBase + 0x19)) = 0;
    {
      s32 *scriptHandlers = (s32 *) 0x08671BD0;
      sub_080C31E8(entityBase + 0x18, entityBase + 0x22, 1, *scriptHandlers);
    }
  }
}
