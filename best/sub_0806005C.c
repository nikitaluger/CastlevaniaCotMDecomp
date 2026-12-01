extern u8 D_02025358[];
extern u8 gCameraState[];
extern u16 gMainWorkspace[];
extern u8 D_020232C9[];
extern u8 D_084428E0[];
struct E600
{
  u8 _0[4];
  u32 f4;
  u8 _8[0x125A];
  u16 f1262;
  u8 _1264[0x1D5];
  u8 f1439;
  u8 _143A[2];
  u8 f143C;
  u8 _143D[7];
  u8 f1444;
  u8 _1445[0xF];
  u32 f1454;
  u8 f1458;
  u8 _1459[3];
  u8 f145C;
  u8 _145D[0xF];
  u16 f146C;
};
s32 sub_0806005C(void)
{
  struct E600 *e;
  u8 *s;
  u8 *eb;
  u16 tmp;
  u8 b6;
  u8 buf[0x20];
  u32 temp;
  int temp2;
  u8 temp3;
  s = D_02025358;
  eb = gCameraState;
  temp2 = *(u8 *) (eb + 0x145C) & 1;
  e = (struct E600 *) eb;
  if (temp2 == 0)
  {
    *(u8 *) (eb + 0x145C) |= 1;
    return 2;
  }
  temp3 = s[0x0C];
  temp = e->f4 & 0x10;
  do { do { b6 = temp3; } while (0); } while (0);
  if (temp)
  {
    goto do_fill;
  }
  if (b6 & 0x80)
  {
    goto chk_146c;
  }
  if (b6 == 0)
  {
    goto chk_146c;
  }
  if (gMainWorkspace[0x14] & 1)
  {
    goto do_fill;
  }
  goto do_buf;
  chk_146c:
  if (e->f146C & 1)
  {
    goto do_fill;
  }

  goto do_buf;
  do_fill:
  {
    volatile u32 *dma;
    u8 v = e->f1439;
    tmp = (u16) ((v << 4) | (e->f1439));
    dma = (volatile u32 *) 0x040000D4;
    dma[0] = (u32) (&tmp);
    dma[1] = 0x06000020 + ((e->f1262 & 0xC) << 12);
    dma[2] = 0x81000010;
    dma[2];
  }

  goto after_dma;
  do_buf:
  {
    volatile u32 *dma;
    
    u8 *tbl = D_084428E0;
    u8 *colors = D_020232C9;
    u8 *colors1 = colors + 1;
    for (temp = 0; temp < 0x20; temp++)
    {
      switch (tbl[temp])
      {
        case 0:
          buf[temp] = (*colors << 4) | *colors;
          break;
        case 1:
          buf[temp] = (*colors << 4) | *colors1;
          break;
        case 0x11:
          buf[temp] = (*colors1 << 4) | *colors1;
          break;
        case 0x10:
          buf[temp] = (*colors1 << 4) | *colors;
          break;
      }

    }

    dma = (volatile u32 *) 0x040000D4;
    dma[0] = (u32) buf;
    dma[1] = 0x06000020 + ((e->f1262 & 0xC) << 12);
    dma[2] = 0x80000010;
    dma[2];
  }

  after_dma:
  if ((b6 & 0x80) || (b6 == 0))
  {
    if ((e->f146C & 1) == 0)
    {
      if (e)
      {
        return 2;
      }
      else
      {
        return 2;
      }
    }
  }
  else
    if ((gMainWorkspace[0x14] & 1) != 0) {

      if (e->f145C & 2)
      {
        e->f145C &= 0xFD;
        e->f143C = e->f1444;
      }
      e->f145C &= 0xFE;
      *((u32 *) (&e->f1454)) += 1;
      return 0;
    }
    return 2;
}
