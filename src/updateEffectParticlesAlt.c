/* Effect update: clears two velocity words in its work state, emits a puff of
 * two particles every sixth frame just above its position, and after 90 frames
 * resets the frame counter and advances the script. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
M2C_UNK spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
M2C_UNK invokeScriptStep(void *, void *, s32);
u8 remainderU8(u8, s32); /* unsigned remainder */
/**
 * Effect-step update: clears the work state's two velocity words, spawns a two-particle puff just
 * above the effect on every sixth frame, and after 90 frames resets the step's phase byte and advances
 * the script through gScriptCallbackTable[0].
 */
void updateEffectParticlesAlt(void *arg0)
{
  void *stepPtr;
  s32 *stepIndexPtr;
  void *workState;
  workState = *((void **) (((s8 *) arg0) + 0x3C));
  *((s32 *) (((s8 *) workState) + 0x10)) = 0;
  stepIndexPtr = ((s8 *) arg0) + 0x22;
  *((s32 *) (((s8 *) workState) + 0x14)) = 0;
  if (remainderU8(*((u8 *) (((s8 *) (((*((s16 *) stepIndexPtr)) * 2) + arg0)) + 0x19)), 6) == 1)
  {
    spawnJitteredParticles(1, 2, *((s32 *) (((s8 *) workState) + 8)), (*((s32 *) (((s8 *) workState) + 0xC))) + 0xFFFC0000, 0x180000, 0x80000);
  }
  stepPtr = ((*((s16 *) stepIndexPtr)) * 2) + arg0;
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) stepIndexPtr)) * 2) + arg0)) + 0x19)))) > 0x5AU)
  {
    *((u8 *) (((s8 *) (((*((s16 *) stepIndexPtr)) * 2) + arg0)) + 0x19)) = 0U;
    stepIndexPtr = &(*((s32 *) 0x08671BB0));
    invokeScriptStep(arg0 + 0x18, arg0 + 0x22, *stepIndexPtr);
  }
}
