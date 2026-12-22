extern void stepDelayTimer(void *, void *);
extern void startEffectTimer(void *, s32, s32);
extern volatile unsigned short sub_08005E80(s32);
extern void sub_0806D588(void *, void *);
extern s32 resolveHorizontalMove(void *);
extern void invokeScriptStep(void *, void *, s32);

/* Tick an airborne actor: when its collision move leaves it in the air, start
 * the fall animation and jump the script step, then run its mover timer and
 * refresh the sprite from the mover. */
/**
 * Tick an airborne actor's movement. Resolves the actor's horizontal move; when that leaves it
 * airborne it starts the fall effect, clears the script slot and advances the actor's script with the
 * callback table's handler. Then counts down the mover timer (resetting it to 16 frames and playing a
 * sound when it expires), ticks the effect timer and refreshes the sprite from the mover.
 */
void updateAirborneActorMove(void *actor)
{
  s32 timer;
  s32 workBase;
  s32 sprite;
  int callbackTableAddr;
  void *mover;
  workBase = *((s32 *) (((s8 *) actor) + 0x6C));
  mover = workBase + 4;
  sprite = *((s32 *) (((s8 *) actor) + 0x38));
  if (resolveHorizontalMove(mover) == 2)
  {
    startEffectTimer(workBase + 0x20, 0, 0x08506414);
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0;
    callbackTableAddr = 0x08671BB0;
    invokeScriptStep(actor + 0x18, actor + 0x22, *((s32 *) callbackTableAddr));
  }
  timer = (*((s32 *) (((s8 *) mover) + 0x14))) - 1;
  *((s32 *) (((s8 *) mover) + 0x14)) = timer;
  if (timer == 0)
  {
    sub_08005E80(0x69);
    *((s32 *) (((s8 *) mover) + 0x14)) = 0x10;
  }
  stepDelayTimer(workBase + 0x20, sprite);
  sub_0806D588(sprite, mover);
}
