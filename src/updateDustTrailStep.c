s32 spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
s32 invokeScriptStep(void *, void *, s32);
u8 remainderU8(u8, s32);   /* unsigned remainder helper: value % divisor */

/* Dust-trail step: give the effect body a slight downward velocity, spawn two
 * particles just below it every sixth frame (step byte % 6 == 1), and after
 * 120 frames reset the step's phase byte and advance the script. */
/**
 * Updates a dust-trail effect step for a scripted entity: clears two work-state fields, spawns two
 * jittered particles just below the entity every sixth frame when the step phase byte mod 6 equals 1,
 * and once the phase byte exceeds 120 frames resets it and advances the script via invokeScriptStep.
 */
void updateDustTrailStep(void *entity)
{
  void *stepEntry;
  void *workState;
  s32 *callbackTable;

  workState = *((void **) (((s8 *) entity) + 0x3C));
  *((s32 *) (((s8 *) workState) + 0x10)) = 0;
  *((s32 *) (((s8 *) workState) + 0x14)) = 0x8000;
  if (remainderU8(*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)), 6) == 1)
  {
    spawnJitteredParticles(1, 2, *((s32 *) (((s8 *) workState) + 8)), (*((s32 *) (((s8 *) workState) + 0xC))) + 0x80000, 0xE0000, 0x100000);
  }
  stepEntry = ((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity;
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)))) > 0x78U)
  {
    *((u8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)) = 0U;
    callbackTable = &(*((s32 *) 0x08671BB0));
    invokeScriptStep(entity + 0x18, entity + 0x22, *callbackTable);
  }
}
