extern void sub_080113A8(void *a, void *b);
extern void _call_via_r1(void *obj, s32 f);
void sub_0803FFBC(u8 *o)
{
  u8 *new_var;
  u8 *a;
  u8 *b;
  u8 *p;
  u32 v;
  u32 result;
  a = *((u8 **) (o + 0x38));
  b = *((u8 **) (o + 0x3C));
  new_var = (u8 *) (b + 0x34);
  p = b + 0x48;
  sub_080113A8(a, b + 0x34);
  if (((*new_var) & 2) != 0)
  {
    _call_via_r1(o, *((s32 *) (o + 0x24)));
    return;
  }
  if ((*((u16 *) (p + 2))) != (*((u16 *) (a + 0x28))))
  {
    *((u16 *) (p + 2)) = *((u16 *) (a + 0x28));
    v = *((u32 *) (b + 8));
    if (1)
    {
      if (((*((u16 *) (a + 2))) & 0x10) != 0)
      {
        result = v + 0xFEFF0000;
      }
      else
      {
        result = v + (128 << 10);
      }
    }
    *((u32 *) (b + 8)) = result;
  }
}
