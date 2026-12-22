/* Draft from identical target sub_08018410, retargeted and judged independently. */
void sub_0801BBB4(void *arg0)
{
  u8 *base;
  u32 mask;
  void *zero;
  u16 *new_var;
  void **p;
  s32 i;
  void *q;
  u16 *vp;
  u16 v;
  base = *((u8 **) (((u8 *) arg0) + 0x3C));
  mask = 1;
  zero = (unsigned int) 0;
  p = (void **) (base + 0x80);
  i = 9;
  do
  {
    q = *p;
    if (q != 0)
    {
      new_var = (u16 *) (((u8 *) q) + 0x64);
      ;
 do { v = *vp; *new_var = (u16) (v | mask); *p = zero; } while (0);
    }
    p++;
  }
  while ((--i) >= 0);
}
