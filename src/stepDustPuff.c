s32 spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
s32 invokeScriptStep(void *, void *, s32);
u8 remainderU8(u8, s32);   /* unsigned remainder helper: value % divisor */

/* Dust-trail variant that hangs in place: clear the effect body's velocity,
 * spawn two particles just above it every sixth frame (step byte % 6 == 1),
 * and after 90 frames reset the step's phase byte and advance the script. */
/**
 * Dust-effect update that hangs in place: clears the work state's velocity, emits two particles just
 * above the effect every sixth frame (step byte mod 6 == 1), and after 90 frames resets the step byte
 * and advances the script via gScriptCallbackTable[0].
 */
void stepDustPuff(void *actor)
{
  void *step;
  s32 *stepPtr;   /* at the step index word first, then reused for the step table */
  void *work;

  work = *((void **) (((s8 *) actor) + 0x3C));
  *((s32 *) (((s8 *) work) + 0x10)) = 0;
  stepPtr = ((s8 *) actor) + 0x22;
  *((s32 *) (((s8 *) work) + 0x14)) = 0;
  if (remainderU8(*((u8 *) (((s8 *) (((*((s16 *) stepPtr)) * 2) + actor)) + 0x19)), 6) == 1)
  {
    spawnJitteredParticles(1, 2, *((s32 *) (((s8 *) work) + 8)), (*((s32 *) (((s8 *) work) + 0xC))) + 0xFFF40000, 0xE0000, 0x140000);
  }
  step = ((*((s16 *) stepPtr)) * 2) + actor;
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) stepPtr)) * 2) + actor)) + 0x19)))) > 0x5AU)
  {
    *((u8 *) (((s8 *) (((*((s16 *) stepPtr)) * 2) + actor)) + 0x19)) = 0U;
    stepPtr = &(*((s32 *) 0x08671BB0));
    invokeScriptStep(actor + 0x18, actor + 0x22, *stepPtr);
  }
}
