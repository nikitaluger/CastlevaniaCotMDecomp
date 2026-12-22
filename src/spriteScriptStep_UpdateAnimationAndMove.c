s32 setObjectAnimation(s32, s32, s32, s32);
s32 advanceAnimTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 invokeScriptStep(void *, void *, s32);

/* Sprite-step script callback: switch the companion sprite to animation 0x33
 * and refresh it, advance the work state's movement, clear a field when flags
 * 0x201 are set, and restart the script when flag 4 is set. */
/**
 * Sprite-step script callback: sets the companion sprite's animation to 0x33 and refreshes it,
 * advances the work state's movement, clears its horizontal velocity when flags 0x201 are set, and
 * restarts the script when flag 4 is set.
 */
void spriteScriptStep_UpdateAnimationAndMove(void *entity)
{
  int callbackTable;
  s32 animInfo;
  s32 sprite;
  void *motion;

  sprite = *((s32 *) (((s8 *) entity) + 0x38));
  motion = *((void **) (((s8 *) entity) + 0x3C));
  animInfo = motion + 0x34;
  setObjectAnimation(sprite, animInfo, 0x33, 0);
  advanceAnimTrack(sprite, animInfo);
  executeMoveCommand(motion, 0x4000, 0);
  if (0x201 & (*((u16 *) (((s8 *) motion) + 2))))
  {
    *((s32 *) (((s8 *) motion) + 0x10)) = 0;
  }
  if (4 & (*((u16 *) (((s8 *) motion) + 2))))
  {
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)) = 0;
    callbackTable = 0x08671BB0;
    invokeScriptStep(entity + 0x18, entity + ((unsigned int) 0x22), *((s32 *) callbackTable));
  }
}
