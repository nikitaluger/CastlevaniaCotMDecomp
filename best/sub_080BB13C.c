extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_08098684(void *, u8, s8);
extern u8 gMainWorkspace[];

void sub_080BB13C(void *entity)
{
  u8 *self = (u8 *) entity;
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *ext = work + 0x48;
  u8 *target = *((u8 **) (self + 0x4C));
  u8 *stepBase;
  s32 v;
  (*((s32 *) (ext + 0x4C)))--;
  {
    u8 *base = gMainWorkspace;
    stepBase = base + 0x174C;
    if ((*((s32 *) stepBase)) <= 0xFFFFFF)
    {
      *((s32 *) (work + 8)) = 0x600000;
      *((u8 *) (target + 0x35)) = 1;
    }
    else
    {
      *((s32 *) (work + 8)) = 0x1A00000;
      *((u8 *) (target + 0x35)) = 0xFF;
    }
    v = *((s32 *) (base + 0x1750));
  }
  *((s32 *) (work + 0xC)) = v;
  if (v <= 0x1A00000)
  {
    if (v <= 0xFFFFFF)
    {
      *((s32 *) (work + 0xC)) = 0xFFFFFF + 1;
    }
  }
  {
    s32 zero = 0;
    *((s32 *) (work + 0x10)) = zero;
    do
    {
      do
      {
        do
        {
          sub_08098684(target, 6, 0);
        }
        while (0);
      }
      while (0);
    }
    while (0);
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = zero;
  }
  {
    s32 *dispatchArg = (s32 *) 0x08671BB0;
    stepBase = self + 0x18;
    do
    {
      invokeScriptStep(stepBase, self + 0x22, *dispatchArg);
    }
    while (0);
  }
  *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) += 1;
  stepBase += (*((s16 *) (self + 0x22))) * 2;
  sub_080C31E0(self, *((void **) ((*((u32 *) (self + 0x14))) + ((*((u8 *) stepBase)) * 4))));
}
