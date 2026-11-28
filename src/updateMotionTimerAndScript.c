typedef s32 M2C_UNK;
M2C_UNK refreshMotionTrail(void *, void *);
M2C_UNK scaleChildMotionParams(void *);
s16 divideInt(s32, s32);
s32 sub_080C31E0(s32, s32);
M2C_UNK sub_080C31E8(void *, void *, s32, s32);

/*
 * Updates an entity's action timer: scales two motion parameters by the time
 * left, then resets the script step or advances the animation when a timer or
 * state threshold is reached.
 */
/* Ticks an actor's motion timer: scales its direction vector by the time left, refreshes the trail, then resets the script step when the timer runs low or scales child motion params and advances the animation. */ void updateMotionTimerAndScript(void *actor)
{
  s32 timeLeft;
  void *motionState;
  s32 *stepCallbackTable;
  void *motion;
  u32 *trigTable;
  u8 temp;
  s16 scaledParam;
  void *subObject;

  motion = *((void **) (((s8 *) actor) + 0x3C));
  motionState = (void *) (((s8 *) motion) + 0x48);
  timeLeft = (*((s32 *) (((s8 *) motion) + 0x134))) - 1;
  *((s32 *) (((s8 *) motion) + 0x134)) = timeLeft;
  if (timeLeft < 0)
  {
    *((s32 *) (((s8 *) motion) + 0x134)) = 0;
  }
  trigTable = (u32 *) 0x08671BFC;
  *((s32 *) (((s8 *) motion) + 0xFC)) = (s32) (((s32) (sub_080C31E0((*((s32 *) (((s8 *) motion) + 0x130))) + 0x4000, *trigTable) * (*((s32 *) (((s8 *) motion) + 0x134))))) >> 7);
  *((s32 *) (((s8 *) motion) + 0x100)) = (s32) (((s32) (sub_080C31E0(*((s32 *) (((s8 *) motion) + 0x130)), *trigTable) * (*((s32 *) (((s8 *) motion) + 0x134))))) >> 7);
  refreshMotionTrail(actor, motionState);
  if (((*((u8 *) (((s8 *) motion) + 0x148))) != 3) && (((s32) (*((s32 *) (((s8 *) motion) + 0x134)))) <= 0x31))
  {
    temp = 0x19;
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + ((s8 *) actor))) + temp)) = 0;
    stepCallbackTable = (s32 *) 0x08671BD0;
    sub_080C31E8(((s8 *) actor) + 0x18, ((s8 *) actor) + 0x22, 4, *stepCallbackTable);
    return;
  }
  if ((*((s32 *) (((s8 *) motionState) + 0xEC))) == 0)
  {
    scaledParam = divideInt((*((s16 *) (((s8 *) (*((void **) (((s8 *) motion) + 0x28)))) + 0xE))) * 5, 4);
    subObject = *((void **) (((s8 *) motion) + 0x28));
    temp = 0;
    *((s16 *) (((s8 *) subObject) + 0xE)) = scaledParam;
    *((s16 *) (((s8 *) (*((void **) (((s8 *) motionState) + 0x114)))) + 0xE)) = divideInt((*((s16 *) (((s8 *) (*((void **) (((s8 *) motionState) + 0x114)))) + 0xE))) * 5, 4);
    scaleChildMotionParams(actor);
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + ((s8 *) actor))) + 0x17)) = temp;
    {
      s32 *pBD8 = (s32 *) 0x08671BD8;
      sub_080C31E8(((s8 *) actor) + 0x18, ((s8 *) actor) + 0x22, 0, *pBD8);
    }
  }
}
