u32 sub_080C40FC(void)
{
  unsigned int p = *((u32 *) 0x03002E34);
  u32 i = 0;
  u32 count = *((u32 *) 0x03002694);
  if (i < count)
  {
    u32 n = count;
    do
    {
      if (((*((u8 *) (p + 0x2A))) & 0x80) == 0)
      {
        return p;
      }
      p += 0x2C;
      i++;
    }
    while (i < (*(&n)));
  }
  return 0;
}
