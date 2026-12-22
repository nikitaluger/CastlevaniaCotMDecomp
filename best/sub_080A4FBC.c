extern void setPolarOffset(u8 *, s32, s32);
extern void advanceMotion(void *, s32);
void sub_080A4FBC(void *arg0)
{
  u8 *self = arg0;
  void *work = *((void **) (self + 0x3C));
  s32 acc;
  s32 sum;
  s32 dir;
  s32 __repair_phase_dir;
  u16 *temp;
  u16 val;
  acc = (*((s32 *) (self + 0x6C))) + 0x2000;
  *((s32 *) (self + 0x6C)) = acc;
  if (acc > 0x1FFFF)
  {
    *((s32 *) (self + 0x6C)) = 0x20000;
  }
  temp = (u16 *) (self + 0x7C);
  sum = (*((u16 *) (self + 0x84))) + (*temp);
  do
  {
    *((u16 *) (self + 0x7C)) = sum;
    dir = *((s16 *) (self + 0x84));
    if (dir < 0)
    {
      if (((u32) (sum << 16)) > 0x40000000)
      {
        val = 0xFF90;
        *((u16 *) (self + 0x84)) = val;
      }
    }
    else
      if (((u32) ((0xFFFFC000 + dir) << 16)) > 0x40000000)
    {
      *((u16 *) (self + 0x84)) = 0x70;
    }
    do
    {
      do { setPolarOffset(work, *((u16 *) (self + 0x7C)), *((s32 *) (self + 0x6C))); } while (0);
      advanceMotion(work, 0);
    }
    while (0);
    __repair_phase_dir = *((s16 *) (self + 0x84));
  }
  while (0);
  if (__repair_phase_dir < 0)
  {
    if (((u32) ((0xFFFFBFFF + (*((u16 *) (self + 0x7C)))) << 16)) <= 0x9FFE0000)
    {
      *((u16 *) work) |= 1;
      return;
    }
  }
  else
    if (((u32) ((0xFFFFC000 + (*((u16 *) (self + 0x7C)))) << 16)) > 0x60000000)
  {
    *((u16 *) work) |= 1;
  }
}
