s32 isSaveSlotValid(u8 slot);

void scanSaveSlotFlags(void *arg0, u8 *arg1)
{
  long long new_var;
  u32 zero = 0;
  u8 *p;
  u8 *flagByte;
  u32 i;
  u32 one;
  *((u32 *) (((u8 *) arg0) + 0x6C)) = zero;
  p = arg1 + 0x638;
  *p = (u8) zero;
  i = 0;
  flagByte = p;
  new_var = 1;
  flagByte++;
  flagByte--;
  one = new_var;
  for (; i <= 7; i++)
  {
    if (isSaveSlotValid((u8) i) != 0)
    {
      *flagByte = (u8) one;
      *((u32 *) (((u8 *) arg0) + 0x6C)) |= one << i;
    }
  }

}
