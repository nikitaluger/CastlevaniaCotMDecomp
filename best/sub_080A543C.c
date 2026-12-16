void sub_080A543C(void *arg0)
{
  s16 temp_r1;
  s32 var_r2;
  void *new_var2;
  u16 *reg;
  s32 new_var;
  if (sub_080C2F24(*((s16 *) (reg = ((s8 *) arg0) + 0x22)), 2) == 0)
  {
    sub_080A5714(arg0, *((s32 *) (((s8 *) arg0) + 0x4C)), *((s32 *) (((s8 *) arg0) + 0x5C)));
  }
  reg = (u16 *) 0x03000830;
  reg[2] = 0x3F40;
  temp_r1 = *((s16 *) reg);
  new_var = (s32) temp_r1;
  if (new_var > 0x3C)
  {
    var_r2 = ((s32) (temp_r1 - 0x3C)) >> 1;
  }
  else
  {
    var_r2 = 0;
  }
  reg[3] = (s16) ((var_r2 << 8) | (0x10 - var_r2));
  if (var_r2 == 0x10)
  {
    new_var2 = arg0;
    sub_080C31E0(new_var2, new_var = *((s32 *) (((s8 *) arg0) + 0x24)));
  }
}
