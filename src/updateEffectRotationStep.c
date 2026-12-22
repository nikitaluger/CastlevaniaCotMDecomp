extern s32 sub_080C31E8(void *, void *, s32, s32);
extern void computeRotatedChildOffset(void *, s32, void *, void *);
/**
 * Updates an effect's step/rotation state: if status bit 0x08 is set, clears a step-table byte and
 * invokes a script step callback; if bit 0x10 is set, clears it and invokes the callback with a
 * different argument; otherwise clamps/adjusts an angle in the linked state and calls
 * computeRotatedChildOffset.
 */
void updateEffectRotationStep(void *arg0)
{
  u8 *effect = arg0;
  u8 *linkedState = *((u8 **) (effect + 0x3C));
  u8 *extState = linkedState + 0x48;
  u16 status;
  u32 statusBit8 = (u16) ((*((u16 *) (effect + 0x64))) & 8);
  u8 *step;
  u8 *__repair_phase_step;
  s32 *dispatch;
  s32 *__repair_phase_dispatch;
  if (statusBit8 != 0)
  {
    {
      u32 stepAddr = ((u32) ((*((s16 *) (effect + 0x22))) * 2)) + ((u32) effect);
      *((u8 *) (stepAddr + 0x19)) = 0;
    }
    dispatch = (s32 *) 0x08671BD0;
    sub_080C31E8(effect + 0x18, effect + 0x22, 3, *dispatch);
    return;
  }
  if ((0x10 & (*((u16 *) (effect + 0x64)))) != 0)
  {
    __repair_phase_step = (u8 *) (((u32) ((*((s16 *) (effect + 0x22))) * 2)) + ((u32) effect));
    *((u8 *) (__repair_phase_step + 0x19)) = statusBit8;
    __repair_phase_dispatch = (s32 *) 0x08671BD0;
    sub_080C31E8(effect + 0x18, effect + 0x22, 4, *__repair_phase_dispatch);
    return;
  }
  {
    s32 angleVal = *((s32 *) (extState + 0xC));
    if (((u32) (angleVal + 0xFFFF4FFF)) <= 0x1FFE)
    {
      *((s32 *) (extState + 0xC)) = 0xC000;
    }
    else
    {
      *((s32 *) (extState + 0xC)) = (angleVal + 0x1200) & 0xFFFF;
    }
    computeRotatedChildOffset(effect, *((s32 *) (extState + 0xC)), linkedState + 8, linkedState + 0xC);
  }
}
