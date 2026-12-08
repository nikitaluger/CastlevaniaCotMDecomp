struct CrossfadeGfxState
{
  u16 pad0;
  u16 pad2;
  u16 f4;
  u16 f6;
  u16 f8;
};
s32 sub_0800583C(s32);
u32 sub_08005820(u32);
void sub_08014848(s32, s32, s32, s32, s32, s32);
void sub_0808BB54(void);
void sub_0808E61C(s32, s32, s32, s32);
void sub_080C31E4(void *, void *, s32);
void sub_0809E0B4(void *arg0)
{
  void *temp_r0;
  void *temp_r4;
  s32 temp_r4_2;
  s32 temp_r6;
  s32 temp_r8;
  u32 temp_r1;
  u32 vmask;
  u32 zero;
  u32 mask7;
  temp_r0 = *((void **) (((u8 *) arg0) + 0x38));
  temp_r4 = *((void **) (((u8 *) arg0) + 0x3C));
  *((u32 *) (((u8 *) arg0) + 4)) = (*((u32 *) (((u8 *) arg0) + 4))) + 1;
  if (((*((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19))) & 2) == 0)
  {
    *((u16 *) temp_r0) = ((*((u16 *) temp_r0)) & 0xFFF) | 0xE000;
  }
  if (((*((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19))) & 7) == 0)
  {
    sub_08014848(2, 1, *((s32 *) (((u8 *) temp_r4) + 8)), (*((s32 *) (((u8 *) temp_r4) + 0xC))) + 0xFFF00000, 0x100000, 0x100000);
  }
  if (((*((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19))) & 7) == 4)
  {
    temp_r8 = *((s32 *) (((u8 *) temp_r4) + 8));
    temp_r4_2 = (*((s32 *) (((u8 *) temp_r4) + 0xC))) + 0xFFF00000;
    temp_r6 = sub_0800583C(0x18000);
    sub_0808E61C(temp_r8, temp_r4_2, temp_r6, 0 - (sub_08005820(0x20000) + 0x18000));
  }
  zero = 0;
  vmask = 0x400 | (*((u16 *) (((u8 *) temp_r0) + 2)));
  *((u16 *) (((u8 *) temp_r0) + 2)) = vmask;
  ((struct CrossfadeGfxState *) 0x03000830)->f4 = 0x3F40;
  temp_r1 = (*((u32 *) (((u8 *) arg0) + 4))) >> 3;
  ((struct CrossfadeGfxState *) 0x03000830)->f6 = (temp_r1 << 8) | (0x10 - temp_r1);
  *((u16 *) (((u8 *) temp_r0) + 4)) = (*((u16 *) (((u8 *) temp_r0) + 4))) + 0x10;
  *((u16 *) (((u8 *) temp_r0) + 6)) = (*((u16 *) (((u8 *) temp_r0) + 6))) - 1;
  if ((*((u32 *) (((u8 *) arg0) + 4))) == 0x80)
  {
 do { *((u8 *) (((u8 *) temp_r0) + 0x2A)) = (*((u8 *) (((u8 *) temp_r0) + 0x2A))) & 0xBF; sub_0808BB54(); *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) = zero; } while (0);
    sub_080C31E4(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, *((s32 *) 0x08671BB0));
  }
}
