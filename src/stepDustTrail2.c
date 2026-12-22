s32 spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
s32 invokeScriptStep(void *, void *, s32);
u8 remainderU8(u8, s32);   /* unsigned remainder helper: value % divisor */

/* Dust-trail step: give the effect body a slight downward velocity, spawn two
 * particles just below it every sixth frame (step byte % 6 == 1), and after
 * 120 frames reset the step's phase byte and advance the script. */
/**
 * Per-frame update of a dust-trail effect: zeroes horizontal velocity, sets a small downward velocity,
 * spawns two jittered particles below the effect every sixth frame (step byte mod 6 == 1), and after
 * 120 frames resets the step byte and advances the script via gScriptCallbackTable[0].
 */
void stepDustTrail2(void *actor)
{
  void *step;
  void *work;
  s32 *stepTable;

  work = *((void **) (((s8 *) actor) + 0x3C));
  *((s32 *) (((s8 *) work) + 0x10)) = 0;
  *((s32 *) (((s8 *) work) + 0x14)) = 0x8000;
  if (remainderU8(*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)), 6) == 1)
  {
    spawnJitteredParticles(1, 2, *((s32 *) (((s8 *) work) + 8)), (*((s32 *) (((s8 *) work) + 0xC))) + 0x80000, 0xE0000, 0x100000);
  }
  step = ((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor;
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)))) > 0x78U)
  {
    *((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0U;
    stepTable = &(*((s32 *) 0x08671BB0));
    invokeScriptStep(actor + 0x18, actor + 0x22, *stepTable);
  }
}
