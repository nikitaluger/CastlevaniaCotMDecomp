extern void invokeScriptStep(void *, void *, s32);

void sub_080A4ED4(u8 *self)
{
  int k2 = 0xFF20;
  *((u16 *) (self + 0x7C)) = 0x4000;
  if ((*((s32 *) (self + 8))) <= ((s32) 0xFF00FFFF))
  {
    *((u16 *) (self + 0x84)) = k2;
  }
  else
  {
    *((u16 *) (self + 0x84)) = 0xE0;
  }
  *((u32 *) (self + 0x6C)) = 0;
  *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = 0;
  {
    s32 *scriptArg = (s32 *) 0x08671BB0;
    invokeScriptStep(self + 0x18, self + 0x22, *scriptArg);
  }
}
