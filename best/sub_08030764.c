extern s32 sub_0805F9B4(s32 a, s32 b);
extern void _call_via_r3(void *a, void *b, s32 c, s32 f);

void sub_08030764(u8 *o)
{
  u8 *a;
  int new_var;
  u8 *b;
  s32 *tp;
  a = *((u8 **) (o + 0x38));
  b = *((u8 **) (o + 0x3C));
  if (((*((u16 *) (o + 0x6C))) & 1) != 0)
  {
    *((u32 *) (b + 0x14)) = 176 << 9;
  }
  else
  {
    *((u32 *) (b + 0x14)) = 0xFFFEA000;
  }
  if ((*((s16 *) (o + 0x5C))) > 0)
  {
    *((u32 *) (b + 0x10)) = 0xFFFDC000;
  }
  else
  {
    *((u32 *) (b + 0x10)) = 144 << 10;
  }
  if (sub_0805F9B4(*((s32 *) (b + 8)), *((s32 *) (b + 0x0C))) != 1)
  {
    return;
  }
  *((u8 *) (a + 0x2A)) &= 0xBF;
  *((u16 *) (o + 0x6C)) &= 0xFFFB;
  {
    new_var = 0;
    *((u8 *) ((o + 0x19) + ((*((s16 *) (o + 0x22))) << 1))) = new_var;
    tp = (s32 *) 0x08671BD0;
    _call_via_r3(o + 0x18, o + 0x22, new_var, *tp);
  }
}
