extern u8 gMainWorkspace[];
extern u8 gGameStatus[];
extern s32 applyAreaEffectBehavior(void *, void *, void *);
extern void _call_via_r1(void *, void *);
void sub_08072ED4(void *arg)
{
  u8 *obj = (u8 *) arg;
  u32 *f6c = *((u32 **) (obj + 0x6c));
  u8 *vec = ((u8 *) f6c) + 4;
  void *o38 = *((void **) (obj + 0x38));
  u8 *gs = gGameStatus;
  if (applyAreaEffectBehavior(arg, o38, vec) == 0)
  {
    u8 state = *((u8 *) (gMainWorkspace + 0x173A));
    s32 v = (u8) (state - 0x17);
    if (((u32) v) <= 2)
    {
      return;
    }
    if (state == ((float) 0x2e))
    {
      _call_via_r1(arg, *((void **) (obj + 0x24)));
    }
    if (gs[0] == 0xff)
    {
      *((u32 *) (obj + 0x6c)) = (((u32) f6c) + ((u32) vec)) + ((u32) o38);
    }
  }
}

