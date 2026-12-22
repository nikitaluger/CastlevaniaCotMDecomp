extern u8 gCameraState[];
extern u8 D_020278D0[];
extern u8 D_080CAFA8[];
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
inline static int inline_fn(u8 arg0)
{
  return (arg0 * 4) + 2;
}

void sub_0800CDBC(u8 *self)
{
  u16 __repair_narrow_0;
  u8 *tbl = D_080CAFA8;
  u8 *base = gCameraState;
  u8 *r4;
  void **lit;
  u32 o;
  u32 temp;
  *((u16 *) (base + 0x1260)) &= 0xDFFF;
  o = D_020278D0[0x64] * 4;
  do
  {
    u16 *temp2;
    do
    {
      temp2 = (u16 *) (base + 0x1262); temp = o + 1;
      *temp2 = (u16) ((u16) ((tbl[temp] << 8) | (tbl[o] << 2)));
    }
    while (0);
    if (tbl[inline_fn(D_020278D0[0x64])] == 0xFF)
    {
      *((u16 *) (base + 0x12A0)) |= 0x2000;
    }
    else
    {
      *((u16 *) (base + 0x12A0)) &= 0xDFFF;
      o = D_020278D0[0x64] * 4;
      __repair_narrow_0 = (u16) ((D_080CAFA8[o + 3] << 8) | (tbl[o + 2] << 2));
      *((u16 *) (base + 0x12A2)) = __repair_narrow_0;
    }
    D_020278D0[0x67] = 0;
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = 0;
    lit = (void **) 0x08671BB0;
    r4 = self + 0x18;
    invokeScriptStep(r4, self + 0x22, *lit);
    (*((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)))++;
  }
  while (0);
  r4 += (*((s16 *) (self + 0x22))) * 2;
  sub_080C31E0(self, *((void **) ((*((u32 *) (self + 0x14))) + ((*((u8 *) r4)) * 4))));
}

