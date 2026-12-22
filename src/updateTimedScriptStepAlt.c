void setAnimationFrame(u32, void *, u32, u32);
void sub_0801BE38(void *, s32);
s32 sub_080C31E0(s32, s32);
void invokeScriptStep(void *, void *, u32);
s32 divInt32(s32, s32);

/** Advances one timed script step: derives a phase from the 60-frame counter,
 *  evaluates the phase function into the step's output value, and when the
 *  step's countdown expires clears the step state and advances the entity's
 *  script. */
void updateTimedScriptStepAlt(void *entity)
{
  u32 *phaseTable;
  u16 zeroU16;
  void *sprite;
  void *scriptState;
  u8 *animState;
  u8 *stepState;
  s32 tmp;
  s32 zero;
  u32 *callbackTable;
  u8 *step;
  sprite = *((void **) (((u8 *) entity) + 0x38));
 if (0) { }
  scriptState = *((void **) (((u8 *) entity) + 0x3C));
  animState = ((u8 *) scriptState) + 0x34;
  stepState = ((u8 *) scriptState) + 0x48;
  setAnimationFrame(sprite, animState, 0xB, 0);
  if ((*((s16 *) (((u8 *) stepState) + 0x24))) > 0x3B)
  {
    *((u16 *) (((u8 *) stepState) + 0x24)) = 0;
  }
  phaseTable = (u32 *) 0x08671BFC;
  *((s32 *) (((u8 *) stepState) + 0x20)) = sub_080C31E0(divInt32(((s32) (*((s16 *) (((u8 *) stepState) + 0x24)))) << 16, 0x3C), *phaseTable) * 2;
  tmp = (*((u16 *) (((u8 *) stepState) + 0x24))) + 1;
  zero = 0;
  *((u16 *) (((u8 *) stepState) + 0x24)) = tmp;
  tmp = (*((u16 *) (((u8 *) stepState) + 0x16))) - 1;
  zeroU16 = (u16) zero;
  *((u16 *) (((u8 *) stepState) + 0x16)) = tmp;
  step = stepState;
  if ((tmp << 16) < 0)
  {
    sub_0801BE38(entity, 2);
    *((s32 *) (((u8 *) step) + 0x20)) = zero;
    *((u16 *) (((u8 *) step) + 0x24)) = zeroU16;
    *((u8 *) (((u8 *) ((((u32) (*((s16 *) (((u8 *) entity) + 0x22)))) * 2) + ((u32) entity))) + 0x19)) = 0;
    callbackTable = (u32 *) 0x08671BB0;
    invokeScriptStep(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, *callbackTable);
  }
}
