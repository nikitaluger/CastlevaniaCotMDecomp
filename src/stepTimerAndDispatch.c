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
M2C_UNK clearAttachedObjectAnimFlags(void *);
M2C_UNK advanceObjectFrame(s32, s32);
M2C_UNK setFadeLevel(s32, s32);
M2C_UNK sub_080C31E8(void *, void *, s32, s32);
inline s32 loadWord(s32 arg0)
{
  return *((s32 *) arg0);
}

/** Actor script step: refresh a linked object's facing, clear its pointer flags,
 * then either finish immediately when the object's finish flag is set, or count
 * down a timer and dispatch a script continuation when the timer expires. */
void stepTimerAndDispatch(void *actor)
{
  s32 motion;
  s32 timer;
  s32 menuCallbackTableAddr;
  s32 *timerPtr;
  s32 timerValue;
  void *workState;
  motion = *((s32 *) (((s8 *) actor) + 0x3C));
  workState = motion + 0x48;
  advanceObjectFrame(motion, *((s32 *) (((s8 *) actor) + 0x4C)));
  do
  {
    clearAttachedObjectAnimFlags(workState);
  }
  while (0)
  ;
  if ((*((s32 *) (((s8 *) workState) + 0x4C))) == 0)
  {
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x17)) = (s8) (*((s32 *) (((s8 *) workState) + 0x4C)));
    menuCallbackTableAddr = 0x08671BD8;
    sub_080C31E8(actor + 0x18, actor + 0x22, 1, loadWord(menuCallbackTableAddr));
    return;
  }
  timer = (*((s32 *) (((s8 *) workState) + 0x40))) + 0xFFFFFA00;
  *((s32 *) (((s8 *) workState) + 0x40)) = timer;
  if (timer < 0)
  {
    *((s32 *) (((s8 *) workState) + 0x40)) = 0;
  }
  setFadeLevel(*((s32 *) (((s8 *) workState) + 0x34)), *((s32 *) (((s8 *) workState) + 0x40)));
  timerValue = *((s32 *) (((s8 *) workState) + 0x40));
  if (timerValue == 0)
  {
    timerPtr = &timerValue;
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = (s8) (*timerPtr);
    timerValue = 0x08671BD0;
    sub_080C31E8(actor + 0x18, actor + 0x22, 1, loadWord(*timerPtr));
  }
}
