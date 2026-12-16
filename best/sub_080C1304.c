void sub_080C1304(u8 *obj, u16 mask, u16 value)
{
  u32 bit_2;
  u32 lock;
  u32 *new_var2;
  volatile int new_var3;
  u8 *rec;
  int new_var;
  int new_var4;
  s32 count;
  u32 bit;
  volatile unsigned short flag;
  lock = *((u32 *) (obj + 0x34));
  if (lock != 0x68736D53)
  {
    return;
  }
  new_var2 = (u32 *) (obj + 0x34);
  new_var4 = 1;
  new_var = (*new_var2) + new_var4;
  *new_var2 = lock;
  *new_var2 = new_var;
  count = *((u8 *) (obj + 8));
  do
  {
    rec = *((u8 **) (obj + 0x2C));
  }
  while ((double) 0);
  bit_2 = 1;
  ;
  if (count > 0)
  {
    do
    {
      if ((mask & bit_2) != 0)
      {
        ;
        if (((*((u8 *) rec)) & 0x80) != 0)
        {
          *((u8 *) (rec + 11)) = (u8) (((s16) value) >> 8);
          *((u8 *) (rec + 13)) = (u8) value;
          *((u8 *) rec) = (*((u8 *) rec)) | 12;
        }
      }
      count--;
      do
      {
        do
        {
          do
          {
            rec += 0x50;
          }
          while (0);
        }
        while (0);
      }
      while (0);
      bit_2 <<= 1;
    }
    while (count > 0);
  }
  bit_2 = 0x34;
  *((u32 *) (obj + bit_2)) = 0x68736D53;
}
