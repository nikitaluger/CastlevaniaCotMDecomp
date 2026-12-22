extern void *copyBytes(void *, void *, u32);
extern void decompressToVram(u32 *, void *);
extern void sub_08061F38(u32, u32);
extern void sub_0806A884(u32, u32);
extern s32 isGameStatusFlagSet(s32);
extern void *createChildObject(void *, s32);
extern void sub_080014D0(s32, s32);
extern void sub_0808BBE0(void *, s32);
extern void updateMenuPaletteDmaType2(void *, u32);
extern void invokeScriptStep(void *, void *);
void sub_0808B688(void *arg)
{
  u8 *obj = (u8 *) arg;
  u8 *ws = (u8 *) 0x02025FF0;
  u8 *cam = (u8 *) 0x02021E90;
  u8 *gs = (u8 *) 0x02025368;
  u32 *tbl = (u32 *) 0x0866F840;
  u8 *hw = (u8 *) 0x040000D4;
  u32 *hdr = (u32 *) 0x080E7364;
  u8 *st;
  s32 x;
  u32 key;
  u8 temp;
  u8 *temp2;
  u8 temp3;
  temp = ws[0x50];
  ws[0x52] = temp;
  temp3 = ws[0x51];
  ws[0x53] = temp3;
  ws[0x50] = gs[0x94];
  ws[0x51] = gs[0x95];
  if (((u8) ws[0x50]) != 0xF)
  {
    st = (u8 *) (tbl[(u8) ws[0x50]] + (((u32) ws[0x51]) * 96));
  }
  else
  {
    st = (u8 *) tbl[(u8) ws[0x50]];
  }
  *((u32 *) (cam + 0x125C)) = 0;
  *((vu16 *) 0x03000830) &= 0xF0FF;
  temp2 = cam + 0x12A0;
  copyBytes((void *) temp2, (void *) (temp2 + ((*((u32 *) (st + 0x30))) << 6)), 0x40);
  copyBytes((void *) (cam + 0x12E0), (void *) ((cam + 0x12E0) + ((*((u32 *) (st + 0x40))) << 6)), 0x40);
  *((u16 *) (cam + 0x1320)) = 0;
  *((u16 *) (cam + 0x1260)) = 0;
  if (*((u32 *) (st + 8)))
  {
    decompressToVram((u32 *) (*((u32 *) (st + 0))), (void *) (*((u32 *) (st + 4))));
  }
  if (*((u32 *) (st + 0x14)))
  {
    decompressToVram((u32 *) (*((u32 *) (st + 0xC))), (void *) (*((u32 *) (st + 0x10))));
  }
  if (*((u32 *) (st + 0x20)))
  {
    decompressToVram((u32 *) (*((u32 *) (st + 0x20))), (void *) (*((u32 *) (st + 0x1C))));
  }
  hdr[0] = *((u32 *) (st + 0x24));
  hdr[1] = *((u32 *) (st + 0x28));
  x = *((s32 *) (st + 0x2C));
  hdr[2] = ((s32) ((((u32) x) + (((u32) x) >> 31)) >> 1)) & 0x7FFFFFFF;
  (void) hdr[2];
  if (*((u32 *) (st + 0x38)))
  {
    hdr[0] = *((u32 *) (st + 0x38));
    hdr[1] = ((u32) cam) + 0x1C9E;
    hdr[2] = ((*((u32 *) (st + 0x3C))) & 0x1C9E) & 0x7FFFFFFF;
  }
  (void) hdr[2];
  if (*((u32 *) (st + 0x48)))
  {
    hdr[0] = *((u32 *) (st + 0x48));
    hdr[1] = ((u32) cam) + 0x249E;
    hdr[2] = ((*((u32 *) (st + 0x4C))) & 0x249E) & 0x7FFFFFFF;
  }
  (void) hdr[2];
  *((vu16 *) (hw + 0x18C2)) = *((u16 *) (st + 0x58));
  sub_08061F38(*((u32 *) (hw + 0x171C)), *((u32 *) (hw + 0x1720)));
  sub_0806A884(*((u32 *) (hw + 0x171C)), *((u32 *) (hw + 0x1720)));
  *((vu16 *) (hw + 0x176C)) = 0x808;
  *((vu16 *) (hw + 0x171C)) = *((u16 *) (st + 0x5A));
  *((vu32 *) (hw + 0x175A)) = 0;
  *((vu32 *) (hw + 0x170A)) = 0;
  *((vu32 *) (hw + 0x1712)) = 0;
  *((vu32 *) (hw + 0x1762)) = 0;
  *((vu8 *) (hw + 0x1460)) = 0;
  *((vu8 *) (hw + 0x1464)) = 0;
  *((vu8 *) (cam + 0x808)) = 0;
  *((vu8 *) (cam + 0x80C)) = 0;
  key = (((u32) ws[0x50]) << 8) + ws[0x51];
  if (((((((((((((key == 0x513) || (key == 0x202)) || (key == 0x10B)) || (key == 0x810)) || (key == 0xA08)) || (key == 0x902)) || (key == 0x111)) || (key == 0x311)) || (key == 0x305)) || (key == 0x506)) || (key == 0x710)) || (key == 0x707)) || (key == 0x71B))
  {
    do { createChildObject(arg, 0x2F); } while (0);
    updateMenuPaletteDmaType2((void *) (ws + 0x14AC), key);
  }
  else
    if (!(key == 0x105))
  {
    if ((key == 0xA0C) || (key == 0xC07))
    {
      updateMenuPaletteDmaType2((void *) key, key);
    }
    else
    {
      updateMenuPaletteDmaType2((void *) 0x105, key);
    }
  }
  else
  {
    isGameStatusFlagSet(0xB3);
    updateMenuPaletteDmaType2(*((void **) (st + 0x58)), key);
  }
  do { sub_0808BBE0(arg, 0); } while (0);
  sub_080014D0(*((s32 *) (ws + 0x186C)), 0x85);
  *((u32 *) (ws + 0x1890)) += 1;
  do { { s32 andMask = ~0x400000; andMask &= *((u32 *) (ws + 0x1844)); *((u32 *) (ws + 0x1844)) = andMask; } } while (0);
  *((u8 *) ((((u8 *) arg) + ((*((u32 *) (((u8 *) arg) + 0x68))) << 1)) + 0x19)) = 0;
  invokeScriptStep((void *) (obj + 0x18), (void *) (((u8 *) arg) + 0x22));
}

