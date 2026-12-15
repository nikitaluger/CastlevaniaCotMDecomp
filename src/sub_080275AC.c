extern void computeRotatedChildOffset(u8 *entity, s32 angle, s32 *outX, s32 *outY);
extern s32 fixedPointDistance(s32 arg0, s32 arg1);
extern s32 getAngleFromDelta(s32 arg0, s32 arg1);
extern s32 sub_080C31E0(s32 arg0, s32 arg1);
extern void sub_080C31E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void *sub_08026C7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gTrigFuncTable;
extern s32 gMenuScriptCallback;
void sub_080275AC(u8 *self)
{
  s32 new_var[2];
  u8 *work;
  u32 k2;
  s32 new_var3;
  u8 *state;
  s32 dx;
  unsigned long new_var5;
  s32 dy;
  s32 angle;
  u8 *linked;
  s32 *trigSlot;
  short new_var4;
  s32 zero;
  int new_var2;
  work = *((u8 **) (self + 0x3C));
  state = work + 0x48;
  computeRotatedChildOffset(self, *((s32 *) (state + 8)), &new_var[0], &new_var[1]);
  dx = new_var[0] - (*((s32 *) (work + 8)));
  dy = new_var[1] - (*((s32 *) (work + 12)));
  if (fixedPointDistance(dx, dy) <= 0x3FFFF)
  {
    *((s32 *) (work + 8)) = new_var[0];
    *((s32 *) (work + 12)) = new_var[1];
  }
  else
  {
    new_var5 = dx;
    angle = getAngleFromDelta(dy, new_var5);
    trigSlot = &gTrigFuncTable;
    *((s32 *) (work + 8)) = (sub_080C31E0(angle + 0x4000, *trigSlot) << 2) + (*((s32 *) (work + 8)));
    *((s32 *) (work + 12)) = (sub_080C31E0(angle, *trigSlot) << 2) + (*((s32 *) (work + 12)));
  }
  do
  {
    if ((*((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19))) > 10)
    {
      k2 = 0x64;
 do { } while (0);
      new_var2 = (*((u16 *) (self + k2))) | 0x20;
      zero = 0;
      dx = new_var2;
      new_var4 = dx;
      linked = *((u8 **) (self + 0x30));
      *((u16 *) (self + 0x64)) = new_var4;
      sub_08026C7C(*((s32 *) (work + 8)), *((s32 *) (work + 12)), *((s16 *) (state + 0x18)), *((s16 *) (state + 0x22)), *((s16 *) (work + 0x1C)));
      linked = *((u8 **) (self + 0x30));
      if (linked != 0)
      {
        sub_080C31E0((s32) linked, *((s32 *) (linked + 0x24)));
      }
      new_var3 = zero;
      *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x17)) = new_var3;
      {
        s32 *slot = &gMenuScriptCallback;
        sub_080C31E8((s32) (self + 0x18), (s32) (self + 0x22), 1, *slot);
        do
        {
        }
        while (0);
        if (1)
        {
        }
      }
    }
  }
  while (0);
}
