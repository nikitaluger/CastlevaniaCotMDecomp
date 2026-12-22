s32 setObjectAnimation(s32, s32, s32, s32);
s32 advanceAnimTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 invokeScriptStep(void *, void *, s32);

/* Sprite-step script callback: switch the companion sprite to animation 0x33
 * and refresh it, advance the work state's movement, clear a field when flags
 * 0x201 are set, and restart the script when flag 4 is set. */
/**
 * Script callback that runs one step of an actor's sprite animation: it points the actor's companion
 * sprite at animation 0x33 and refreshes it, advances the work state's movement track, clears a work
 * field when flags 0x201 are set, and restarts the actor's script when flag 4 is set.
 */
void spriteStepCallback(void *actor)
{
  s32 track;
  s32 sprite;
  unsigned int scriptTable;
  void *workState;

  sprite = *((s32 *) (((s8 *) actor) + 0x38));
  workState = *((void **) (((s8 *) actor) + 0x3C));
  track = workState + 0x34;
  setObjectAnimation(sprite, track, 0x33, 0);
  advanceAnimTrack(sprite, track);
  executeMoveCommand(workState, 0x4000, 0);
  if (0x201 & (*((u16 *) (((s8 *) workState) + 2))))
  {
    *((s32 *) (((s8 *) workState) + 0x10)) = 0;
  }
  if (4 & (*((u16 *) (((s8 *) workState) + 2))))
  {
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0;
    scriptTable = 0x08671BB0;
    invokeScriptStep(actor + 0x18, actor + 0x22, *((s32 *) scriptTable));
  }
}
