void sub_080489BC(void *arg0)
{
  void *new_var;
  void *r9;
  void *r10;
  void *r8;
  void *sp0;
  s32 flag;
  s32 flag_b1;
  s8 *new_var3;
  s32 r4;
  s32 rr;
  s32 new_var2[2];
  s32 r6;
  s32 r2;
  u16 *tbl;
  u16 val;
  s32 i;
  r9 = arg0;
  r10 = *((void **) (((u8 *) arg0) + 0x38));
  r8 = *((void **) (((u8 *) arg0) + 0x3C));
  sp0 = ((u8 *) r8) + 0x34;
  tbl = ((u8 *) r8) + 0x48;
  do
  {
    setSpriteFacingToTarget(r10, *((s32 *) (((u8 *) r8) + 8)));
  }
  while (0);
  do
  {
    if (applyHomingContactRecoil(r10, sp0, r8, tbl) != 0)
    {
      if ((*((u8 *) (((u8 *) r9) + 0x4C))) != 0)
      {
        flag = (*((u16 *) (((u8 *) r10) + 2))) & 0x10;
        if (flag)
        {
          new_var2[0] = *(new_var3 = &(*((s8 *) tbl)));
          r6 = new_var2[0] + 1;
        }
        else
        {
          new_var2[0] = 8 - (*((s8 *) tbl));
          r6 = new_var2[0] - 1;
        }
        new_var = r8;
        r4 = spawnObjectAtAngle(r9, new_var, new_var2[0], 0);
        rr = spawnObjectAtAngle(r9, r8, r6, 0);
        if ((r4 != 0) || (rr != 0))
        {
          *((u8 *) tbl) = (*((u8 *) tbl)) + 1;
        }
      }
      else
      {
        flag_b1 = (*((u16 *) (((u8 *) r10) + 2))) & 0x10;
        if (flag_b1)
        {
          new_var2[0] = *new_var3;
        }
        else
        {
          new_var2[0] = 8 - (*((s8 *) tbl));
        }
        rr = spawnObjectAtAngle(r9, r8, new_var2[0], 0);
        if (rr != 0)
        {
          *((u8 *) tbl) = (*((u8 *) tbl)) + 1;
        }
      }
    }
  }
  while (0);
  r2 = *((s8 *) tbl);
  tbl = (u16 *) 0x080CF900;
  r8 = *((void **) (((u8 *) arg0) + 0x3C));
  new_var2[1] = *((u8 *) (((u8 *) r9) + 0x4C));
  val = tbl[new_var2[1]];
  if (r2 == val)
  {
    sub_08049160(r10, sp0, tbl, 0);
    i = *((s16 *) (((u8 *) r9) + 0x22));
    ((u8 *) r9)[(i * 2) + 0x19] = 0;
    r2 = 0x08671BB0;
    {
      s32 *tp = (s32 *) r2;
      invokeScriptStep(((u8 *) r9) + 0x18, ((u8 *) r9) + 0x22, *tp);
    }
  }
}
