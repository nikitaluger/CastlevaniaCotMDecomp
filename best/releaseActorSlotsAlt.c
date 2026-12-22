/* Draft from identical target releaseActorSlots, retargeted and judged independently. */
void releaseActorSlotsAlt(void *arg0)
{
  u8 *base;
  u32 mask;
  void *zero;
  void **p;
  s32 i;
  void *q;
  u16 *vp;
  u16 *new_var;
  u16 v;
  base = *((u8 **) (((u8 *) arg0) + 0x3C));
  mask = 2;
  zero = 0;
  p = (void **) (base + 0x58);
  i = 5;
  do
  {
    q = *p;
 do { if (q != 0) { new_var = (u16 *) (((u8 *) q) + 0x5C); ; v = *vp; *new_var = (u16) (v | mask); *p = zero; } p++; } while (0);
  }
  while ((--i) >= 0);
}
