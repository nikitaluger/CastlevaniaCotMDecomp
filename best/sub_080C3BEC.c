void sub_080C3BEC(u32 arg0)
{
  u32 *cntp = (u32 *) 0x030026BC;
  u32 *maxp = (u32 *) 0x03002690;
  u32 idx = *cntp;
  u32 n;
  u32 *arr;
  u32 *base;
  u32 *curp;
  u32 *parp;
  u32 curval;
  u32 off;
  u32 mask;
  u32 parent;
  if (idx < (*maxp))
  {
    n = idx + 1;
    *cntp = n;
    arr = (u32 *) (*((u32 *) 0x03002700));
    off = n << 2;
    *((u32 *) (((u32) arr) + off)) = arg0;
    if (n > 1)
    {
      u32 temp;
      mask = 0xFFFFF;
      do { temp = arg0 & mask;
      if (temp < ((*((u32 *) (((u32) arr) + ((parent = n >> 1) << 2)))) & mask))
      {
        do
        {
          base = (u32 *) (*((u32 *) 0x03002700));
          curp = (u32 *) (((u32) base) + off);
          curval = *curp;
          off = parent << 2;
          parp = (u32 *) (((u32) base) + off);
          *curp = *parp;
          *parp = curval;
          if (parent <= 1)
          {
            break;
          }
          parent >>= 1;
        }
        while (((short) (curval & mask)) < ((*((u32 *) (((u32) base) + (parent * 4)))) & mask));
      } } while (0);
    }
  }
}

