typedef s32 (*TrigFn)(s32);
typedef void (*ScriptFn)(void *, void *, s32);
extern TrigFn gTrigFuncTable;
extern ScriptFn gMenuScriptCallback;
extern void refreshMotionTrail(u8 *, u8 *);
void sub_080A6AB0(void *actor)
{
  s32 v_a1;
s32 __repair_phase_v_a1;
  u8 *self = (u8 *) actor;
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *state = work + 0x48;
  s32 *ctr = (s32 *) (work + 0x110);
  s32 *other = (s32 *) (state + 0xC8);
  s32 v;
  s32 __repair_subtotal;
  
  s32 mag;
  TrigFn fn;
  v = *ctr;
  if (v > 0)
  {
    __repair_subtotal = 0x20;
    __repair_phase_v_a1 = v - __repair_subtotal;
    *ctr = __repair_phase_v_a1;
    if (__repair_phase_v_a1 < 0)
    {
      v_a1 = 0;
      *ctr = v_a1;
    }
    v = *other;
  }
  else
  {
    v += 0x20;
    *ctr = v;
    if (v <= 0)
    {
      goto alt;
    }
    *ctr = 0;
    v = *other;
  }
  if ((v + 1) > (0 + 1))
  {
    v_a1 = (*((s32 *) (state + 0xC0))) - 0x4000;
  }
  else
  {
    alt:
    v_a1 = (*((s32 *) (state + 0xC0))) + 0x4000;

  }
  v_a1 &= 0xFFFF;
  fn = gTrigFuncTable;
  __repair_phase_v_a1 = fn(v_a1 + 0x4000);
  mag = *other;
  do
  {
    if (mag < 0)
    {
      mag = -mag;
    }
    v = __repair_phase_v_a1 * mag;
    *((s32 *) (state + 0xB4)) = v >> 10;
  }
  while (0);
  __repair_phase_v_a1 = fn(v_a1);
  mag = *other;
  if (mag < 0)
  {
    mag = -mag;
  }
  v = __repair_phase_v_a1 * mag;
  *((s32 *) (state + 0xB8)) = v >> 10;
  refreshMotionTrail(self, state);
  if ((*other) == 0)
  {
    __repair_phase_v_a1 = *((s16 *) (self + 0x22));
    *((u8 *) ((self + (__repair_phase_v_a1 * 2)) + 0x17)) = 0;
    ((void (*)(void *, void *, s32)) gMenuScriptCallback)(self + 0x18, self + 0x22, 0);
  }
}

