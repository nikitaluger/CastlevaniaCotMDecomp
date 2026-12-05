extern u8 D_08100010[];
struct S2
{
  u8 pad[2];
  u16 f2;
};
inline static int inline_fn(u8 *arg0)
{
  return (*arg0) != 0;
}

void sub_080AF954(u8 *arg0)
{
    int named_sum;
  char pad;
  u8 *obj = *((u8 **) (arg0 + 0x38));
  struct S2 *objFlags = (struct S2 *) obj;
  u8 *state = *((u8 **) (arg0 + 0x3C));
  u8 *p60 = arg0 + 0x60;
  u8 *p54 = arg0 + 0x54;
  u8 *part = state + 0x48;
  if (((*(arg0 + 0x4c)) == 0) && ((*(arg0 + 0x50)) == 0))
  {
    *((u8 *) (obj + 0x2a)) &= 0xbf;
  }
  *((s32 *) (state + 8)) = *((s32 *) (arg0 + 0x6c));
  *((s32 *) (state + 0xc)) = *((s32 *) (arg0 + 0x7c));
  if (((s8) (*(arg0 + 0x58))) == 1)
  {
    objFlags->f2 |= 0x10;
  }
  else
  {
    objFlags->f2 = objFlags->f2 & 0xffef;
  }
  if (((*p60) == 0) || ((*p54) != 0))
  {
    u8 *s0 = *((u8 **) (state + 0x28));
    u8 *s1 = *((u8 **) part);
    u8 *s2 = *((u8 **) (part + 4));
    *(s2 + 1) = 0;
    *(s1 + 1) = 0;
    *(s0 + 1) = 0;
  }
  else
  {
    u8 *s0 = *((u8 **) (state + 0x28));
    u8 *s1 = *((u8 **) part);
    volatile char idx = (3 * (*(arg0 + 0x50))) + (12 * (*(arg0 + 0x4c)));
    u8 *s2 = *((u8 **) (part + 4));
    *(s0 + 1) = (*(u8 *)(idx + (u8 *)D_08100010));
    *(s1 + 1) = (*(u8 *)((named_sum = idx + 1) + (u8 *)D_08100010));
    *(s2 + 1) = D_08100010[idx + 2];
  }
  if (inline_fn(p60))
  {
    objFlags->f2 &= 0xfbff;
  }
  else
  {
    objFlags->f2 |= 0x400;
  }
}

