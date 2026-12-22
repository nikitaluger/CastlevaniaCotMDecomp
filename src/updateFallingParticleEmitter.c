extern s32 spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
extern void sub_080C31E0(void *, s32);
extern u8 remainderU8(u8, s32);
/* work+0x14 (the work state's y velocity), work+0x10 and the patrol counter at
 * work+0x4C are zeroed. If the script-action byte mod 6 is 1, spawn one particle
 * at the work position; if the byte exceeds 0x3C, abort the script. */
inline s8 *workPlus14(void *arg0)
{
  return ((s8 *) arg0) + 0x14;
}

/**
 * Falling-particle emitter step: clears the motion body's vertical velocity and the patrol counter,
 * spawns one particle of kind 1 every sixth tick, and once the step phase byte passes 0x3C hands the
 * entity to the next script handler at +0x24.
 */
void updateFallingParticleEmitter(void *entity)
{
  s8 *patrolState;
  s32 x;
  void *motion;
  motion = *((void **) (((s8 *) entity) + 0x3C));
  patrolState = (s8 *) (motion + 0x48);
  *((s16 *) (patrolState + 4)) = (*((s32 *) (((s8 *) motion) + 0x10)) = (*((s32 *) workPlus14(motion)) = 0));
  if (remainderU8(*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)), 6) == 1)
  {
    x = *((s32 *) (((s8 *) motion) + 8));
    spawnJitteredParticles(1, 1, x, (*((s32 *) (0xC + ((s8 *) motion)))) + 0xFFF00000, 0xE0000, 0x100000);
  }
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)))) > 0x3CU)
  {
    sub_080C31E0(entity, *((s32 *) (((s8 *) entity) + 0x24)));
  }
}
