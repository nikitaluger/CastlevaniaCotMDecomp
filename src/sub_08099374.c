extern void sub_080114A8(s32, s32, s32, s32);
extern void sub_0809C4E0(s32, s32);
extern void startScriptStep(void *, void *, s32);
inline static void sub_0809C4E0_2(int a1, s32 a0)
{
  sub_0809C4E0(a0, a1);
}

void sub_08099374(void *actor)
{
  u8 *self = (u8 *) actor;
  void *entry_2;
  s32 arg = *((s32 *) (self + 0x38));
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *slot;
  u8 *p;
  u8 zero;
  s16 k2;
  s32 arg2 = (s32) (work + 0x34);
  slot = work + 0x48;
  sub_080114A8(arg, arg2, 0, 0);
  sub_0809C4E0_2(0, *((s32 *) (slot + 8)));
  k2 = 0;
  p = work + 4;
  *((u8 *) (slot + 0x1D)) = 1;
  *((u8 *) (work + 0x69)) = 0;
  *((u8 *) (work + 0x6A)) = k2;
  k2 = 0x19;
  {
    u32 flags = *((u16 *) p);
    u32 newFlags = 4;
    zero = 0;
    newFlags |= flags;
    *((u16 *) p) = newFlags;
  }
  *((u8 *) ((self + (((s32) (*((s16 *) (self + 0x22)))) * 2)) + k2)) = zero;
  {
    void *entry;
    void (*handler)(void *, void *);
    handler = *((void (**)(void *, void *)) 0x08671BB0);
    entry = self + 0x18;
    startScriptStep(entry, self + 0x22, (s32) (*((void (**)(void *, void *)) 0x08671BB0)));
    *((u8 *) ((self + (((s32) (*((s16 *) (self + 0x22)))) * 2)) + 0x19)) += 1;
    entry_2 = ((u8 *) entry) + (((s32) (*((s16 *) (self + 0x22)))) * 2);
    (*((void (**)(void *)) ((*((u32 *) (self + 0x14))) + ((*((u8 *) entry_2)) * 4))))(actor);
  }
}
