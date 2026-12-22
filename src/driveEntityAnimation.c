/* Drive an entity's animation from a target object's state: tick the sound
 * counter, play a sound, then on states 2 or 0 update the pose, frame data and
 * animation command. */
extern void setObjectAnimation(s32, s32, s32, s32);
extern void copyPoseAttrs(void *, s32);
extern void playSoundPeriodically(s32, void *, s32);
extern void sub_0809E4F8(void *);
extern s32 getTargetState(s32);
extern void invokeScriptStep(void *, void *, s32);

/**
 * Drives an entity's animation from its motion object: plays the periodic sound, ticks the animation,
 * and on motion states 2 or 0 updates the pose, frame data and script command.
 */
void driveEntityAnimation(void *arg0)
{
  u8 *entity = arg0;
  s32 sprite = *(s32 *)((u8 *)entity + 0x38);
  u8 *object = *(u8 **)((u8 *)entity + 0x3C);
  u8 *animData = object + 0x34;
  u8 *motion = object + 0x48;
  playSoundPeriodically(0x16E, object + 0x8C, 0x0C);
  sub_0809E4F8(arg0);
  if (getTargetState(*(s32 *)(motion + 0x28)) == 2)
  {
    *(u8 *)(motion + 0x0D) = 1;
    *(s32 *)(object + 0x0C) = *(s32 *)(motion + 0x08) + (s32)0xFFDE0000;
    setObjectAnimation(sprite, (s32)animData, 0x1A, 1);
  }
  {
    s32 state = getTargetState(*(s32 *)(motion + 0x28));
    if (state == 0)
    {
      *(u8 *)(*(u8 **)(object + 0x28) + 0x01) = 1;
      copyPoseAttrs(*(u8 **)(object + 0x28), 0x081019AC);
      *(s32 *)(motion + 0x44) = state;
      *(u8 *)((u8 *)entity + ((*(s16 *)((u8 *)entity + 0x22)) * 2) + 0x19) = (u8)state;
      {
        s32 *animTable = (s32 *)0x08671BB0;
        u8 *animFrame = (u8 *)entity + 0x18;
        invokeScriptStep(animFrame, (u8 *)entity + 0x22, *animTable);
      }
    }
  }
}
