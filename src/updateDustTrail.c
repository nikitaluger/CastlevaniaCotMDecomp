/* Dust-trail step: stop the effect body's horizontal velocity, give it a small
 * downward drift, spawn two particles below it every sixth frame, and after
 * 120 frames reset the script phase byte and advance the script. */
extern s32 spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u8 remainderU8(u8, s32);

/**
 * Updates one frame of the dust-trail effect: stops the effect body's horizontal velocity and gives it
 * a downward drift, spawns two particles below it every sixth frame, and after 120 frames resets the
 * step phase byte and advances the script.
 */
void updateDustTrail(void *entity)
{
  void *workState;
  void *stepPtr;
  s32 *handlerTable;
  s32 stepOffset;

  workState = *((void **) (((s8 *) entity) + 0x3C));
  *((s32 *) (((s8 *) workState) + 0x10)) = 0;
  *((s32 *) (((s8 *) workState) + 0x14)) = 0x8000;
  if (remainderU8(*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)), 6) == 1)
  {
    spawnJitteredParticles(1, 2, *((s32 *) (((s8 *) workState) + 8)), (*((s32 *) (((s8 *) workState) + 0xC))) + 0x100000, 0x120000, 0x40000);
  }

  stepOffset = (*((s16 *) (((s8 *) entity) + 0x22))) * 2;
  stepPtr = (void *)(stepOffset + (s32)entity);
  if (((u32) (*((u8 *) (((s8 *) stepPtr) + 0x19)))) > 0x78U)
  {
    *((u8 *) (((s8 *) stepPtr) + 0x19)) = 0U;
    handlerTable = (s32 *) 0x08671BB0;
    invokeScriptStep(entity + 0x18, entity + 0x22, *handlerTable);
  }
}
