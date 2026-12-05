struct WS_FIELDS
{
  u8 _0[0x18A8];
  u8 roomIdx;
  u8 _pad[0x19];
  u16 flags;
};
extern struct WS_FIELDS gMainWorkspace;
struct CamEntry
{
  s32 x;
  s32 y;
  u8 _pad[0x38];
};
struct CS_1278
{
  u8 _0[0x1278];
  struct CamEntry cams[1];
};
extern struct CS_1278 gCameraState;
extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08094374(s32);
extern u8 *allocMotionTracker(void);
extern void sub_080C31E0(u8 *, s32);
extern void startScriptStep(void *, void *, s32);
extern void sub_08094324(void);
extern void sub_08094344(void);
extern u32 D_0866FA4C[];
typedef struct 
{
  u16 f0;
  u8 pad[2];
} Row_D_08100818;
extern Row_D_08100818 D_08100818[];
extern s32 gScriptCmdCallbackTable;
struct __rows_D_0866FA4C_4
{
  struct 
  {
    u32 m0;
  } e[1];
};
inline static int inline_fn(unsigned char arg0)
{
  return arg0;
}

void sub_08093B78(u8 *a)
{
  s32 wide_sum;
  u8 *source;
  u8 *sprite;
  u8 *work;
  u8 *stateTail;
  u8 *obj;
  s16 *params;
  s16 *params_w1;
  u32 idx;
  u32 xAdj;
  u32 yAdj;
  s32 slot_1;
  s32 slot_2;
  s32 slot_3;
  u8 command;
  s32 *callbacks;
  s32 zero;
  u8 *temp;
  u8 *temp2;
  source = *((u8 **) (a + 0xAC));
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    sub_080C31E0(a, *((s32 *) (a + 0x24)));

    return;
  }
  *((u32 *) (a + 0x38)) = (u32) sprite;
  allocWorkSlot(a, 0, 0x44, 0);
  work = *((u8 **) (a + 0x3C));
  if (work == 0)
  {
    sub_080C31E0(a, *((s32 *) (a + 0x24)));

    return;
  }
  *((u32 *) (work + 0x24)) = *((u32 *) (a + 0x24));
  *((u32 *) (a + 0x24)) = ((u32) sub_08094324) + 1;
  params = *((s16 **) (source + 4));
  *((u32 *) (work + 8)) = (u32) (((s32) params[0]) << 16);
  *((u32 *) (work + 0xC)) = (u32) (((s32) params[1]) << 16);
  {
    u16 flags = (*((u16 *) sprite)) | gMainWorkspace.flags;
    zero = 0;
    *((u16 *) sprite) = flags;
  }
  *((u32 *) (sprite + 0x1C)) = 0x8000000C;
  xAdj = gCameraState.cams[(idx = gMainWorkspace.roomIdx) + 1].x;
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (work + 8))) - ((xAdj + 0x8000) & 0xFFFF0000);
  do { yAdj = gCameraState.cams[idx + 1].y;
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (work + 0xC))) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
  stateTail = work + 0x34;
  *((u32 *) (work + 0x34)) = (u32) sub_08094374(*((s32 *) (sprite + 0x18)));
  if (sub_08094374(*((s32 *) (sprite + 0x18))) < 0)
  {
    sub_080C31E0(a, *((s32 *) (a + 0x24)));

    return;
  }
  obj = allocMotionTracker();
  *((u32 *) (stateTail + 4)) = (u32) obj;
  if (obj == 0)
  {
    sub_080C31E0(a, *((s32 *) (a + 0x24)));

    return;
  } } while (0);
  goto main;
  main:
  *((u8 *) (obj + 1)) = 7;

  *((u16 *) (obj + 2)) = (u16) zero;
  params_w1 = *((s16 **) (source + 4));
  *((u16 *) (obj + 4)) = (u16) params_w1[0];
  wide_sum = params_w1[1] + 1;
  *((u16 *) (obj + 6)) = (u16) wide_sum;
  *((u16 *) (obj + 8)) = 0x10;
  *((u16 *) (obj + 0xA)) = 8;
  *((u32 *) (obj + 0xC)) = (u32) a;
  *((u32 *) (stateTail + 8)) = 0;
  *((u16 *) (work + 4)) = 0x10;
  *((u32 *) (sprite + 0x24)) = ((struct __rows_D_0866FA4C_4 *) D_0866FA4C)->e[(u32) (*((s32 *) (work + 0x34)))].m0;
  *((u16 *) (sprite + 0x28)) = D_08100818[(u32) (*((s32 *) (work + 0x34)))].f0;
  *((u32 *) (a + 0x9C)) = inline_fn(((u32) sub_08094344) + 1);
  *((u16 *) (a + 2)) |= 0x1000;
  slot_1 = *((s16 *) (a + 0x22));
  *((u8 *) ((a + 0x19) + (slot_1 * 2))) = 0;
  callbacks = gScriptCmdCallbackTable;
  startScriptStep(a + 0x18, a + 0x22, *callbacks);
  slot_2 = *((s16 *) (a + 0x22));
  *((u8 *) ((a + 0x19) + (slot_2 * 2))) += 1;
  slot_3 = *((s16 *) (a + 0x22));
  command = *((u8 *) ((a + 0x18) + (slot_3 * 2)));
  sub_080C31E0(a, *((u32 *) ((*((u32 *) (a + 0x14))) + (command * 4))));
}

