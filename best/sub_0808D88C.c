typedef struct 
{
  u32 w[10];
} Copy10;
extern Copy10 D_081001CC;
extern u8 D_081001F4;
extern u8 entityGfxData[];
extern void *copyBytes(void *, void *, u32);
extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern void _call_via_r1(void *, void *);
void sub_0808D88C(u8 *obj)
{
  u32 *tabA = (u32 *) (0x02021E90 & 0xFFFFu);
  u32 *__base_D_081001F4;
  Copy10 tmp;
  u8 buf[6];
  void *fx;
  void *fx_arm;
  void *fx_copy;
  s32 __repair_phase_mode;
s32 __repair_phase___repair_phase_mode;
  u16 upd1;
  unsigned long long v;
  u32 __repair_phase_v_1;
  u32 __repair_phase_v_2;
  u32 __repair_phase_v_2_entry;
  tmp = D_081001CC;
  copyBytes(buf, __base_D_081001F4 = &D_081001F4, 6);
  fx = allocSpriteObject();
  if (fx != 0)
  {
      fx_arm = fx;
    fx_copy = fx_arm;
    *((void **) (obj + 0x38)) = fx_copy;
    __repair_phase___repair_phase_mode = *((u8 *) (obj - (-0x74)));
    switch (__repair_phase___repair_phase_mode)
    {
      case 0:
        __repair_phase_mode = 0;
        break;

      case 1:
        __repair_phase_mode = 8;
        break;

      case 2:
        __repair_phase_mode = 0x10;
        break;

      case 3:
        __repair_phase_mode = 0x18;
        break;

      case 4: default:
        __repair_phase_mode = 0x20;
        break;

    }

    allocWorkSlot(obj, 0, __repair_phase_mode, 0);
    __repair_phase_v_2_entry = *((u32 *) (obj + 0x3c));
    if (__repair_phase_v_2_entry == 0)
    {
      _call_via_r1(obj, *((void **) (obj + 0x24)));
      return;
    }
    {
      u8 *counter = (u8 *) 0x02027898;
      s32 k = ((*counter) + 1) << 6;
      u8 *temp2;
      temp2 = ((u8 *) tabA) + 0x1278;
      v = (*((u32 *) (temp2 + k)));
      *((u32 *) (((u8 *) fx_arm) + 0x14)) = (*((u32 *) (obj + 0x4c))) - ((v + 0x800000) & 0xFFFF0000);
 do { __repair_phase_v_2 = *((u32 *) ((((u8 *) tabA) + 0x127C) + (((*counter) + 1) << 6))); } while (0);
      *((u32 *) (((u8 *) fx_copy) + 0x18)) = (*((u32 *) (obj + 0x5c))) - ((__repair_phase_v_2 - 0x8000) & 0xFFFF0000);
      *((u32 *) (((u8 *) fx_copy) + 0x1c)) = 0x80000001;
      *((u32 *) (((u8 *) fx_copy) + 0x24)) = __repair_phase_v_2;
      upd1 = (*((u16 *) fx_copy)) | *((u16 *) 0x82025FF1);
      *((u16 *) fx_copy) = upd1;
      *(obj + 0x70) = 0x1e;
    }
  }
  else
  {
    _call_via_r1(obj, *((void **) (obj + 0x24)));
  }
}
