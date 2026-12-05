extern s32 checkGlobalStateChange(void *, void *, void *);
extern void advanceRoomScroll(void *, s32);
extern void setSpriteScreenPosition(void *, void *);
extern void setDirectionVector(void *, u32);
extern void *sub_08016A2C(s32, void *, void *);
extern void playSound(s32);
extern void *gScriptCmdCallbackTable;
extern void *gScriptStepCallbacks;
struct GameWorkspace
{
  u8 _0[0x1510];
  u8 f1510;
  u8 _1[0x1728 - 0x1511];
  s32 f1728;
  s32 f172C;
  u8 _2[0x173A - 0x1730];
  u8 f173A;
  u8 _3[0x1744 - 0x173B];
  s32 f1744;
  s32 f1748;
};
extern struct GameWorkspace gMainWorkspace;
inline static u8 inline_fn(u8 *arg0)
{
  return *((u8 *) arg0);
}

void sub_0806ED1C(void *arg0)
{
  u8 *a = (u8 *) arg0;
  u8 *work = (*((u8 **) (a + 0x6C))) + 4;
  u8 *sprite = *((u8 **) (a + 0x38));
  s32 status;
  s32 __repair_phase_status;
  s32 status_web;
  s32 flag;
  s32 idx;
  s32 __repair_phase_idx;
  s32 __repair_phase___repair_phase_idx;
  s32 idx_b;
  s32 zero;
  u8 *extra;
  u8 *result;
  __repair_phase_status = checkGlobalStateChange(a, sprite, work);
  if (__repair_phase_status != 0)
  {
    return;
  }
  if ((--(*((s32 *) (work + 0x10)))) != 0)
  {
    return;
  }
  if (((u8) (gMainWorkspace.f173A - 0x10)) > 1)
  {
    ((void (*)(void *)) (*((void **) (a + 0x24))))(a);
    return;
  }
  { advanceRoomScroll(a, 0); }
  if ((*((u16 *) (a + 0x84))) == 2)
  {
 do { *((s32 *) work) = gMainWorkspace.f1744; } while (0);
  }
  else
  {
    *((s32 *) work) = gMainWorkspace.f1728;
  }
  if ((*((u16 *) (a + 0x84))) == 2)
  {
    *((s32 *) (work + 4)) = *((s32 *) (gMainWorkspace.f1748 - 0x140000));
  }
  else
  {
    *((s32 *) (work + 4)) = *((s32 *) (gMainWorkspace.f172C - 0x140000));
  }
  setSpriteScreenPosition(sprite, work);
  sprite[0x2A] |= 0x40;
  *((s32 *) (sprite + 0x24)) = 0x084729A4;
  *((s32 *) (work + 0x1C)) = 0x80000;
  flag = *((u16 *) (a + 0x84));
  __repair_phase_status = (flag == 1) ? (0xE0) : (0);
  *((u8 *) (work + 0x20)) = __repair_phase_status;
  if ((*((u16 *) ((*((u8 **) ((*((u8 **) (a + 0x28))) + 0x38))) + 2))) & 0x10)
  {
    *((u8 *) (work + 0x20)) = (__repair_phase_status == 0) ? (0x80) : (0xA0);
  }
  *((u8 *) (work + 0x21)) = 0;
  *((s32 *) (work + 0x10)) = 0;
  do { do { idx = *((u8 *) (work + 0x20));
  setDirectionVector(work, idx);
  zero = 0;
  extra = *((u8 **) (work + 0x3C)); } while (0); } while (0);
  *((u16 *) (sprite + 4)) = 0x100;
  *((u16 *) (sprite + 6)) = 0x100;
  status_web = 0x100 - inline_fn(work + 0x20);
  *((u16 *) (sprite + 8)) = status_web << 8;
  __repair_phase_idx = (&gMainWorkspace)->f1510 & 5;
  extra[1] = __repair_phase_idx;
  result = (u8 *) sub_08016A2C(__repair_phase_idx, &gMainWorkspace.f1510, extra);
  if (result == NULL)
  {
    __repair_phase___repair_phase_idx = *((s16 *) (work + 0x22));
    *((u8 *) ((a + (__repair_phase___repair_phase_idx * 2)) + 0x19)) = zero;
    ((void (*)(void *, void *, s32)) (*((void **) gScriptStepCallbacks)))(a + 0x18, a + 0x22, 7);
  }
  else
  {
    *((s32 *) (work + 0x24)) = 0x100;
    *((s32 *) (work + 0x40)) = (s32) result;
    *((u8 *) (work + 0x44)) = inline_fn(result + 1);
    idx_b = *((s16 *) (work + 0x22));
    *((u8 *) ((a + (idx_b * 2)) + 0x19)) = zero;
    ((void (*)(void *, void *)) (*((void **) gScriptCmdCallbackTable)))(a + 0x18, a + 0x22);
  }
  playSound(0x8F);
}
