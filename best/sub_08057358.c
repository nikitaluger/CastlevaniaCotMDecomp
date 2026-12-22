extern s32 sub_08005910(s32 a, s32 b);
extern s32 sub_0801473C(s32 a, s32 b);
extern void sub_080146D0(void *a, s32 b, s32 c);
extern s32 sub_080C2F20(s32 a, s32 b);
extern void invokeScriptStep(void *a, void *b, void *c);
extern void initProjectilePositionFromParams(void *a, void *b, void *c, void *d);

struct S_02025FF0_sub {
    u8 _0[0x174C];
    u32 field_0x174C;
    u32 field_0x1750;
};
extern struct S_02025FF0_sub gMainWorkspace;

void sub_08057358(void *arg0)
{
  void *sprite;
  void *work;
  u8 *state;
  s32 facing_1;
  s32 __repair_phase_facing_1;
  s32 angle;
  s32 __repair_phase_angle;
  s32 diff;
  s32 __repair_phase_diff;
  s16 idx;
  u8 *part;
  sprite = *((void **) (((u8 *) arg0) + 0x38));
  work = *((void **) (((u8 *) arg0) + 0x3C));
  state = ((u8 *) work) + 0x48;
  __repair_phase_angle = *((s32 *) (state + 0x0C));
  angle = sub_08005910(gMainWorkspace.field_0x1750 - (*((u32 *) (((u8 *) work) + 0x0C))), gMainWorkspace.field_0x174C - (*((u32 *) (((u8 *) work) + 0x08))));
  diff = sub_0801473C(__repair_phase_angle, -angle);
  if (diff < 0)
  {
    *((s32 *) (state + 0x0C)) = (*((s32 *) (state + 0x0C))) - 0x200;
  }
  else
  {
    *((s32 *) (state + 0x0C)) = (*((s32 *) (state + 0x0C))) + 0x200;
  }
  *((s32 *) (state + 0x10)) += 0x400;
  if ((*((s32 *) (state + 0x10))) > 0x10000)
  {
    *((s32 *) (state + 0x10)) = 0x10000;
  }
  __repair_phase_facing_1 = *((s32 *) (state + 0x14));
  angle = sub_08005910(gMainWorkspace.field_0x1750 - (*((u32 *) (((u8 *) work) + 0x0C))), gMainWorkspace.field_0x174C - (*((u32 *) (((u8 *) work) + 0x08))));
  __repair_phase_diff = sub_0801473C(__repair_phase_facing_1, angle);
  if (__repair_phase_diff < 0)
  {
    *((s32 *) (state + 0x14)) -= 0x80;
  }
  else
  {
    *((s32 *) (state + 0x14)) += 0x80;
  }
  sub_080146D0(work, *((s32 *) (state + 0x14)), *((s32 *) (state + 0x10)));
  *((u32 *) (state + 0x04)) += *((u32 *) (((u8 *) work) + 0x10));
  *((u32 *) (state + 0x08)) += *((u32 *) (((u8 *) work) + 0x14));
  idx = *((s16 *) (((u8 *) arg0) + 0x22));
  part = (u8 *) ((idx * 2) + ((s32) arg0));
  {
    if (part[0x19] == 0x3C)
    {
      s32 a;
      s32 r;
      s32 r_b1;
      {
        s32 t = sub_08005910(gMainWorkspace.field_0x1750 - (*((u32 *) (((u8 *) work) + 0x0C))), gMainWorkspace.field_0x174C - (*((u32 *) (((u8 *) work) + 0x08)))) + 0x7FFF;
        a = t - (~(*((s32 *) (state + 0x0C))));
      }
      a &= 0xFFFF;
      ;
      if ((0x10000 - a) < a)
      {
        r_b1 = sub_080C2F20(__repair_phase_facing_1, 0x0F);
        *((s32 *) (state + 0x18)) = r_b1;
      }
      else
      {
        r = sub_080C2F20(a, 0x0F);
        *((s32 *) (state + 0x18)) = -r;
      }
      *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) = 0;
      {
        u32 *scriptTable = (u32 *) 0x08671BB0;
        invokeScriptStep(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, (void *) (*scriptTable));
      }
    }
  }
  initProjectilePositionFromParams(arg0, sprite, work, state);
}
