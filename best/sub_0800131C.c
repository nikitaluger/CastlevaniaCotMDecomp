u8 *sub_0800131C(u8 *arg0, u8 *arg1, s32 (*fn)(u8 *, u32), u32 arg3)
{
  u8 *r5;
  u8 *r4;
  u32 t;
  short new_var;
  do
  {
    do
    {
      r5 = arg0;
    }
    while (0);
  }
  while (0);
  if (arg1 != 0)
  {
    do
    {
      r5 = arg1;
    }
    while (0);
    goto descend;
  }
  search:
  if (fn(r5, arg3) != 0)
  {
    return r5;
  }

  descend:
  r4 = *((u8 **) (r5 + 0x30));

  if (r4 != 0)
  {
    do
    {
      do
      {
        do
        {
          r5 = r4;
        }
        while (0);
      }
      while (0);
      if (fn(r4, arg3) != 0)
      {
        return r4;
      }
      r4 = *((u8 **) (r4 + 0x30));
    }
    while (r4 != 0);
  }
  ancestor:
  t = *((u32 *) (r5 + 0x28));

  if (t == 0)
  {
    goto __shared_return_0;
  }
  r5 = (u8 *) t;
  if (r5 == arg0)
  {
    goto __shared_return_0;
  }
  t = *((u32 *) (r5 + 0x2C));
  if (t != 0)
  {
    new_var = t;
    r5 = (u8 *) new_var;
    goto search;
  }
  __shared_return_0:
  return 0;

}
