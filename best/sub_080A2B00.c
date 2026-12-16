void sub_080A2B00(void *arg0)
{
  u8 *new_var5;
  u8 *sprite = *((u8 **) (((u8 *) arg0) + 0x38));
  u8 *cmdArray;
  u8 *sprite_2;
  u8 *new_var4;
  u8 *work = *((u8 **) (((u8 *) arg0) + 0x3C));
  int new_var2;
  s16 k2;
  s16 new_var3;
  int scriptOff;
  s32 *table;
  u16 new_var;
  scriptOff = 2;
  scriptOff = (*((s16 *) (((u8 *) arg0) + 0x22))) * scriptOff;
  if ((*((u8 *) ((((u32) scriptOff) + ((u32) arg0)) + 0x19))) & 2)
  {
    do
    {
    }
    while (0);
    {
      u16 v = (*((u16 *) sprite)) & 0x0fff;
      s32 mask = (s32) 0xFFFFC000;
      if (work)
      {
        arg0 = sprite;
        new_var = v;
      }
      else
      {
        arg0 = sprite;
        new_var = v;
      }
 do { new_var2 = new_var | mask; *((u16 *) arg0) = new_var2; } while (0);
    }
  }
  sprite = (s32 *) 0x08101AC4;
  new_var4 = ((u8 *) arg0) + 0x50;
  table = sprite;
  advanceMotion(work, table[*((u8 *) new_var4)]);
  scriptOff = (new_var3 = *((s16 *) (((u8 *) arg0) + 0x22))) * 2;
  if ((*((u8 *) ((((u32) scriptOff) + ((u32) arg0)) + 0x19))) == 0x1e)
  {
    *((u8 *) ((*((u8 **) (work + 0x28))) + 1)) = 0;
  }
  scriptOff = (*((s16 *) (((u8 *) arg0) + 0x22))) * 2;
  k2 = 0x40;
  new_var3 = k2;
  if (((*((u8 *) ((((u32) scriptOff) + ((u32) arg0)) + 0x19))) > 0x1e) && ((*((u8 *) ((((u32) scriptOff) + ((u32) arg0)) + 0x19))) & 1))
  {
    cmdArray = sprite;
    cmdArray += 0x2a;
    *((u8 *) cmdArray) &= 0xbf;
  }
  else
  {
    sprite += 0x2a;
    cmdArray = sprite;
    *((u8 *) cmdArray) |= new_var3;
    sprite_2 = arg0;
  }
  new_var5 = (u8 *) ((((*((s16 *) (((u8 *) arg0) + 0x22))) * 2) + ((u32) arg0)) + 0x19);
  if ((*new_var5) == 0x3c)
  {
    sub_080C31E0(arg0, *((void **) (((u8 *) arg0) + 0x24)));
  }
}
