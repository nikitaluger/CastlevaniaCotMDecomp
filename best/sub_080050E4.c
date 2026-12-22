extern void sub_08005258(void *);
extern s32 sub_080056D0(s32, s32);
extern s32 isWorldPointVisible(s32, s32, s32);
extern u8 *createChildObject(void *, s32);
inline static int inline_fn(s32 arg0, s32 arg1)
{
  return (0x02025BD0 + (arg0 << 2)) + (arg1 << 6);
}

void sub_080050E4(u8 *a, u32 b, u32 c, u32 flags)
{
  s32 row;
  s32 colLo;
  s32 rowLo;
  s32 rowHi;
  s32 col;
  s32 colHi;
  
  s32 cnt;
  u8 *ent;
  s32 ok;
  u8 *p;
  s32 temp;
s32 __repair_phase_temp;
  do
  {
    if (flags != 0)
    {
      sub_08005258(a);
      row = b >> 28;
      col = c >> 28;
    }
    else
    {
      row = b >> 25;
      col = c >> 25;
    }
  }
  while (0);
  colLo = 0;
  if (col > 0)
  {
    colLo = col - 1;
  }
  colHi = (*((u32 *) 0x02025FE4)) - 1;
  if (col < colHi)
  {
    col++;
    colHi = col;
  }
  rowLo = 0;
  if (row > 0)
  {
    rowLo = row - 1;
  }
  rowHi = (*((u32 *) 0x02025FDC)) - 1;
  if (row < rowHi)
  {
    row++;
    rowHi = row;
  }
  for (row = rowLo; row <= rowHi; row++)
  {
    for (col = colLo; col <= colHi; col++)
    {
      u32 temp3;
      temp3 = (*((u32 *) 0x02025FE4)) * row;
      __repair_phase_temp = *((u32 *) 0x02025BC4);
      ent = *((u8 **) ((__repair_phase_temp + (temp3 * 8)) + (col * 8)));
      cnt = *((s32 *) ((((*((u32 *) 0x02025BC4)) + (((*((u32 *) 0x02025FE4)) * row) << 3)) + (col << 3)) + 4));
      for (temp = 0; temp < cnt; temp++)
      {
        if (((*((u32 *) inline_fn(col, row))) & (1u << temp)) != 0)
        {
          goto next;
        }
        if ((*((s16 *) (ent + 2))) != 0)
        {
          if (((*((u32 *) (0x02025BA0 + (((*((u16 *) (ent + 2))) & 0xE0) >> 3)))) & (1u << ((*((u16 *) (ent + 2))) & 0x1F))) == 0)
          {
            goto next;
          }
        }
        if (flags == 0)
        {
          ok = sub_080056D0((*((s16 *) (ent + 4))) << 16, (*((s16 *) (ent + 6))) << 16);
        }
        else
        {
          ok = isWorldPointVisible((*((s16 *) (ent + 4))) << 19, (*((s16 *) (ent + 6))) << 19, (*((s16 *) (ent + 8))) << 19);
        }
        if (ok == 0)
        {
          goto next;
        }
        p = createChildObject(a, *((s16 *) ent));
        if (p == 0)
        {
          goto next;
        }
        __repair_phase_temp = ((col << 8) | row); *((u32 *) (p + 0x4C)) = __repair_phase_temp | (temp << 16);
        *((u32 *) inline_fn(col, row)) |= 1u << temp;
        next:
        ent = ent + 12;

      }

    }

  }

}

