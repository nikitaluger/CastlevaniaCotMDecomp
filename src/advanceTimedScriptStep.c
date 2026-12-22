s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 checkActorViewBounds(s32);
s32 invokeScriptStep(void *, void *, s32);

/* Timed effect update: once it has lived 30 frames (and its parent does not
 * report the motion finished), it switches the sprite to animation 9 or 0x11
 * depending on the work flag 0x10, clears its step index and advances the
 * script. */
/**
 * Timed script-step update for an actor: once the current step has run more than 30 frames and the
 * actor is still inside the camera view, it switches the sprite to animation 9 or 17 (selected by
 * work-state flag 0x10), resets the step timer and advances the script.
 */
void advanceTimedScriptStep(void *actor)
{
  s32 subObjects[2];
  s32 animState;
  void *workState;
  subObjects[1] = *((s32 *) (((s8 *) actor) + 0x38));
  subObjects[0] = *((s32 *) (((s8 *) actor) + 0x3C));
  animState = subObjects[0] + 0x34;
  workState = (void *)(subObjects[0] + 0x48);
  if ((checkActorViewBounds(subObjects[1]) != 1) && (((u32) (*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)))) > 0x1EU))
  {
    s32 *scriptCallbacks;
    if (0x10 & (*((u8 *) (((s8 *) workState) + 0xD))))
    {
      setObjectAnimationFrame(subObjects[1], animState, 9, 0);
    }
    else
    {
      setObjectAnimationFrame(subObjects[1], animState, 0x11, 0);
    }
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0;
    scriptCallbacks = (s32 *)0x08671BB0;
    invokeScriptStep(actor + 0x18, actor + 0x22, *scriptCallbacks);
  }
}
