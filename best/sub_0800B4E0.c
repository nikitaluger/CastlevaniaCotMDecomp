extern void sub_08005E80(u16 snd);
extern s32 sub_080C2F24(s32 a, s32 b);
extern void sub_0800BDBC(u8 *dst, u8 *a, u8 *b);
extern void sub_080C31E4(u8 *a, u8 *b, u32 fn);

void sub_0800B4E0(u8 *obj)
{
  u8 *sc;
  u8 *ctx;
  u16 f;
  s32 v;
  ctx = *(u8 **)(obj + 0x3C);
  v = *(s8 *)(obj + 0x5C);
  sc = (u8 *)0x02021E90;
  f = *(u16 *)(sc + 0x1470);
  if ((f & 0xC0) != 0xC0)
  {
    if ((f & 0x40) != 0)
    {
      if ((s8)*(u8 *)(obj + 0x5C) <= 8) *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) + 27);
      else *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) - 9);
    }
    else if ((f & 0x80) != 0)
    {
      if ((s8)*(u8 *)(obj + 0x5C) > 26) *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) - 27);
      else *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) + 9);
    }
  }
  if (((*(u16 *)(sc + 0x1470)) & 0x30) != 0x30)
  {
    if (((*(u16 *)(sc + 0x1470)) & 0x20) != 0)
    {
      if (sub_080C2F24((s8)*(u8 *)(obj + 0x5C), 9) == 0) *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) + 8);
      else *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) - 1);
    }
    else if (((*(u16 *)(sc + 0x1470)) & 0x10) != 0)
    {
      if (sub_080C2F24((s8)*(u8 *)(obj + 0x5C), 9) == 8) *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) - 8);
      else *(u8 *)(obj + 0x5C) = (u8)(*(u8 *)(obj + 0x5C) + 1);
    }
  }
  if (((*(u16 *)(((u8 *)0x02021E90) + 0x1470)) & 0x300) != 0x300)
  {
    if (((*(u16 *)(((u8 *)0x02021E90) + 0x1470)) & 0x200) != 0) (*(u8 *)(obj + 0x58))--;
    f = *(u16 *)(sc + 0x1470);
    if ((f & 0x100) != 0) (*(u8 *)(obj + 0x58))++;
    if ((s8)*(u8 *)(obj + 0x58) < 0) *(u8 *)(obj + 0x58) = 0;
    if ((s8)*(u8 *)(obj + 0x58) > 7) *(u8 *)(obj + 0x58) = 7;
    if ((f & 0x300) != 0) sub_08005E80(0x156);
  }
  f = *(u16 *)(sc + 0x146C);
  if ((f & 8) != 0)
  {
    if ((s8)*(u8 *)(obj + 0x5C) == 35)
    {
      *(u8 *)(ctx + 0x639) = 1;
      *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25) = 0;
      goto finish;
    }
    *(u8 *)(obj + 0x5C) = 35;
  }
  if (v != (s8)*(u8 *)(obj + 0x5C)) sub_08005E80(0x156);
  f = *(u16 *)(sc + 0x146C);
  if ((f & 2) != 0)
  {
    if ((s8)*(u8 *)(obj + 0x58) != 0)
    {
      sub_08005E80(0x158);
      if ((s8)*(u8 *)(obj + 0x58) == 7)
      {
        if (*(u8 *)(ctx + 0x607) != 0)
        {
          *(u8 *)(ctx + 0x607) = 0;
          goto next;
        }
      }
      (*(u8 *)(obj + 0x58))--;
      *(u8 *)(ctx + 0x600 + (s8)*(u8 *)(obj + 0x58)) = 0;
      goto next;
    }
    *(u8 *)(ctx + 0x639) = 0;
    *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25) = 0;
    goto finish;
  }
  next:
  f = *(u16 *)(sc + 0x146C);
  if ((f & 1) != 0)
  {
    if ((*(u8 *)(0x080CAB1C + (s8)*(u8 *)(obj + 0x5C))) != 0xFE)
    {
      { u32 compared = *(u8 *)(0x080CAB1C + (s8)*(u8 *)(obj + 0x5C)); if (compared == 0xFF)
      {
        *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25) = 0;
        *(u8 *)(ctx + 0x639) = 1;
        sub_0800BDBC(ctx + 0x600, ctx + 0x600, (u8 *)(((*(u16 *)(sc + 0x12A2) & 0xC) << 12) + 0x06004A20));
        goto finish;
      }
      else
      {
        *(u8 *)(ctx + 0x600 + (s8)*(u8 *)(obj + 0x58)) = compared;
        if ((s8)*(u8 *)(obj + 0x58) > 6)
        {
          *(u8 *)(obj + 0x5C) = 35;
          sub_08005E80(0x157);
          goto endpath;
        }
        (*(u8 *)(obj + 0x58))++;
        goto endpath;
      } }
    }
    else
    {
      if ((s8)*(u8 *)(obj + 0x58) == 0)
      {
        *(u8 *)(ctx + 0x639) = 0;
        *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25) = 0;
        goto finish;
      }
      sub_08005E80(0x158);
      if ((s8)*(u8 *)(obj + 0x58) == 7)
      {
        if (*(u8 *)(ctx + 0x607) != 0)
        {
          *(u8 *)(ctx + 0x607) = 0;
          goto endpath;
        }
      }
      (*(u8 *)(obj + 0x58))--;
      *(u8 *)(ctx + 0x600 + (s8)*(u8 *)(obj + 0x58)) = 0;
      goto endpath;
    }
  }
  endpath:
  sub_0800BDBC(ctx + 0x600, ctx + 0x600, (u8 *)(((*(u16 *)(sc + 0x12A2) & 0xC) << 12) + 0x06004A20));
  finish:
  sub_080C31E4(obj + 0x18, obj + 0x22, *(u32 *)0x08671BB0);
}





