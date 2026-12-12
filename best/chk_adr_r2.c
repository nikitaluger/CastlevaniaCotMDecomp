inline static int inline_fn(u32 arg0, u32 arg1, int arg2)
{
  return (arg0 < 0x0810C738) || ((arg1 >> arg2) != 0);
}

void chk_adr_r2(s32 arg0, s32 arg1, u32 arg2, unsigned short arg3)
{
  if ((arg2 >> 0x19) == 0)
  {
    if (1)
    {
      if (inline_fn(arg2, arg2, 0x0E))
      {
        arg3 = 0;
      }
    }
  }
}

