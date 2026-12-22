s32 sub_080C36E4(s32, volatile int);
void sub_08004484(void *arg0, s32 arg1, s32 arg2_in, s32 arg3, s32 arg4)
{
  s32 arg2;
  s32 sp4;
  s32 sp8;
  s32 sp14;
  s32 spC;
  s32 sp10;
  s32 sp18;
  s32 sp20;
  s32 sp24;
  s32 sp1C;
  s32 sp28;
  s32 sp2C;
  s32 sp30;
  s32 temp_r4;
  s16 temp_r4_2;
  s16 temp_r4_3;
  s16 temp_r4_4;
  s32 temp_r1_2;
  s32 temp_r2;
  s32 temp_r2_2;
  s32 temp_r8;
  s32 temp_r8_2;
  s32 temp_r9;
  s32 temp_r9_2;
  s32 var_r2;
  s32 var_r2_2;
  s32 var_r2_3;
  s32 var_r2_4;
  s32 var_r3_2;
  s32 var_r3_3;
  s32 var_r4;
  s32 var_r5;
  s32 var_r5_2;
  u16 *temp_r6;
  s32 var_r0_2;
  u16 var_r10;
  u16 var_r10_2;
  u16 temp;
  sp4 = arg3;
  arg2 = arg2_in;
  do { sp10 = *((u16 *) (((char *) arg0) + 0)); } while (0); do { temp = 0x100 & sp10; } while (0);
  if (!temp)
  {
    s32 sp30_arm;
    s32 sp2C_arm;
    sp14 = *((s32 *) (((char *) arg0) + 0x14));
    sp18 = *((s32 *) (((char *) arg0) + 4));
    if (0x4000 & (*((u16 *) (((char *) arg0) + 2))))
    {
      sp1C = 5;
      if (0x8000 & (*((u16 *) (((char *) arg0) + 2))))
      {
        s32 temp_r8_a1;
        temp_r8_a1 = 4;
        sp20 = temp_r8_a1;
      }
      else
      {
        sp20 = 6;
      }
    }
    else
    {
      sp1C = 6;
      if (0x8000 & (*((u16 *) (((char *) arg0) + 2))))
      {
        s32 temp_r8_a2;
        temp_r8_a2 = 5;
        sp20 = temp_r8_a2;
      }
      else
      {
        sp20 = 6;
      }
    }
    var_r3_2 = arg2;
    sp28 = *((s32 *) (((char *) arg0) + 0xC));
    for (;;)
    {
      if (var_r3_2 <= arg4)
      {
        sp24 = ((s32) (0x20 & var_r3_2)) >> sp20;
        do { var_r2 = var_r3_2 >> 2; } while (0);
        if ((*((u16 *) (((char *) arg0) + 0))) & 0x200)
        {
          temp_r4 = *((s16 *) (((char *) arg0) + 0x12));
          var_r10 = 1;
          sp30_arm = var_r3_2;
          var_r2 = sub_080C36E4(var_r2, temp_r4);
          if (var_r2 < 0)
          {
            do
            {
              var_r2 += temp_r4;
            }
            while (0);
          }
        }
        else
        {
          var_r10 = 0;
          if ((var_r2 >= 0) && (var_r2 < ((s32) (*((s16 *) (((char *) arg0) + 0x12))))))
          {
            var_r10 = 1;
          }
        }
        do { temp_r8 = sp28 + (((*((s16 *) (((char *) arg0) + 0x10))) * var_r2) * 2); } while (0);
        var_r5 = arg1;
        sp2C_arm = var_r3_2 + 1;
        if (var_r5 <= sp4)
        {
          temp_r2 = var_r3_2 & 3; temp_r9 = temp_r2 * 8;
          do
          {
            temp_r6 = ((sp14 + ((sp24 + (((s32) (0x20 & var_r5)) >> sp1C)) << 0xB)) + ((var_r3_2 & 0x1F) << 6)) + ((var_r5 & 0x1F) * 2);
            if (var_r10 == 0)
            {
              *temp_r6 = var_r10;
            }
            else
            {
              temp_r2 = var_r5 >> 2;
              if ((*((u16 *) (((char *) arg0) + 0))) & 0x400)
              {
                temp_r4_2 = *((s16 *) (((char *) arg0) + 0x10));
                sp30_arm = var_r3_2;
                var_r2_2 = sub_080C36E4(temp_r2, temp_r4_2);
                if (var_r2_2 < 0)
                {
                  do
                  {
                    var_r2_2 += temp_r4_2;
                  }
                  while (0);
                }
                *temp_r6 = *((u16 *) (((var_r5 & 3) * 2) + (((((u16 *) temp_r8)[var_r2_2] << 5) + sp18) + temp_r9)));
              }
              else
                if ((temp_r2 >= 0) && (temp_r2 < ((s32) (*((s16 *) (((char *) arg0) + 0x10))))))
              {
                *temp_r6 = *((u16 *) (((var_r5 & 3) * 2) + (((((u16 *) temp_r8)[temp_r2] << 5) + sp18) + temp_r9)));
              }
              else
              {
                *temp_r6 = 0;
              }
            }
            do
            {
              var_r5 += 1;
            }
            while (0);
          }
          while (var_r5 <= sp4);
        }
        var_r3_2 = sp2C_arm;
        continue;
      }
      break;
    }

    return;
  }
  temp_r1_2 = 0x10 << (((u16) (*((u16 *) (((char *) arg0) + 2)))) >> 0xE);
  spC = temp_r1_2;
  sp8 = temp_r1_2 - 1;
  do { sp10 = *((s32 *) (((char *) arg0) + 4)); } while (0);
  var_r3_2 = arg2;
  if ((var_r3_2 - 1) >= arg4)
  {
    return;
  }
  loop_4:
  var_r2_3 = var_r3_2 >> 2;

  if ((*((u16 *) (((char *) arg0) + 0))) & 0x200)
  {
    temp_r4_3 = *((s16 *) (((char *) arg0) + 0x12));
    sp30 = var_r3_2;
    var_r2_3 = sub_080C36E4(var_r2_3, temp_r4_3);
    if (var_r2_3 < 0)
    {
      do
      {
        var_r2_3 += temp_r4_3;
      }
      while (0);
    }
    var_r10_2 = 1;
  }
  else
  {
    var_r10_2 = 0;
    if ((var_r2_3 >= 0) && (var_r2_3 < ((s32) (*((s16 *) (((char *) arg0) + 0x12))))))
    {
      var_r10_2 = 1;
    }
  }
  temp_r8_2 = (*((s32 *) (((char *) arg0) + 0xC))) + (((*((s16 *) (((char *) arg0) + 0x10))) * var_r2_3) * 2);
  temp_r9_2 = (*((s32 *) (((char *) arg0) + 0x14))) + (spC * (var_r3_2 & sp8));
  var_r5_2 = arg1;
  sp2C = var_r3_2 + 1;
  if (var_r5_2 <= sp4)
  {
    var_r3_3 = (var_r3_2 & 3) * 4;
    do
    {
      var_r0_2 = var_r10_2;
      if (((u16) var_r0_2) != 0)
      {
        temp_r2_2 = var_r5_2 >> 2;
        if ((*((u16 *) (((char *) arg0) + 0))) & 0x400)
        {
          temp_r4_4 = *((s16 *) (((char *) arg0) + 0x10));
          sp30 = var_r3_3;
          var_r2_4 = sub_080C36E4(temp_r2_2, (int) temp_r4_4);
          if (var_r2_4 < 0)
          {
            do
            {
              var_r2_4 += temp_r4_4;
            }
            while (0);
          }
          var_r0_2 = *((u16 *) ((var_r3_3 + ((((u16 *) temp_r8_2)[var_r2_4] * 0x10) + sp10)) + (var_r5_2 & 3)));
        }
        else
          if ((temp_r2_2 >= 0) && (temp_r2_2 < ((s32) (*((s16 *) (((char *) arg0) + 0x10))))))
        {
          var_r0_2 = *((u16 *) ((var_r3_3 + ((((u16 *) temp_r8_2)[temp_r2_2] * 0x10) + sp10)) + (var_r5_2 & 3)));
        }
        else
        {
          var_r0_2 = 0;
        }
      }
      *((s32 *) (temp_r9_2 + (var_r5_2 & sp8))) = (u16) var_r0_2;
      do
      {
        var_r5_2 += 2;
      }
      while (0);
    }
    while (var_r5_2 <= sp4);
  }
  var_r3_2 = sp2C;
  if (var_r3_2 <= arg4)
  {
    goto loop_4;
  }
}

