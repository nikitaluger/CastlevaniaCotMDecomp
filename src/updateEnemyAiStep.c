/* Enemy AI step: when the script action is 0x1E or the move-state flag at +0x10
 * is set, refresh the animation (frame 0x22 when flagged, 9 otherwise), then
 * clear the action byte and advance the script. */
s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 invokeScriptStep(void *, void *, s32);
/**
 * Enemy AI step update: when the current step has run 30 frames or the move-state flag is set, it
 * refreshes the sprite animation (frame 0x22 when flagged, 9 otherwise), resets the step counter and
 * advances the script.
 */
void updateEnemyAiStep(void *actor)
{
  s32 *scriptCallbacks;
  s32 sprite;
  s32 workState;
  s32 animState;
  void *moveState;
  sprite = *((s32 *) (((s8 *) actor) + 0x38));
  workState = *((s32 *) (((s8 *) actor) + 0x3C));
  animState = workState + 0x34;
  moveState = workState + 0x48;
  if (((*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19))) == 0x1E) || (1 & (*((u8 *) (((s8 *) moveState) + 0x10)))))
  {
    if (1 & (*((u8 *) (((s8 *) moveState) + 0x10))))
    {
      setObjectAnimationFrame(sprite, animState, 0x22, 0);
    }
    else
    {
      setObjectAnimationFrame(sprite, animState, 9, 0);
    }
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0;
    scriptCallbacks = (s32 *) 0x08671BB0;
    invokeScriptStep(actor + 0x18, actor + 0x22, *scriptCallbacks);
  }
}
