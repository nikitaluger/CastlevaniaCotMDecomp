extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *entity, s32 heapId, s32 size, s32 slot);
extern void sub_080C31E0(s32, s32);
extern void startScriptStep(void *, void *, s32);
extern u8 *sub_08015914(void);
extern void sub_0809324C(void *);
extern void sub_08093274(void *);
extern void sub_0801131C(void *, void *, void *);
extern s32 sub_080932F8(s32);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u8 D_08100648[];
extern u8 D_08100698[];
struct TrackerFields2
{
  u8 f0;
  u8 f1;
  u16 f2;
  u16 f4;
  u16 f6;
  u16 f8;
  u16 fA;
  u32 fC;
};
inline static u16 inline_fn(u8 *arg0)
{
  return *((u16 *) arg0);
}

void sub_08092CD4(u8 *a)
{
  u8 *src;
  u8 *sprite;
  u8 *work;
  u8 *stateTail;
  u8 *obj;
  s32 check;
  short zero;
  u32 offset;
  u32 __repair_phase_offset;
  u8 *new_var;
  u8 *workspace;
  u8 *coordTable;
  u8 *coordXPtr;
  u32 yAdj;
  s32 diffY;
  u8 command;
  u8 *callbacks;
  u8 *entry;
  u8 *entry_b1;
  s32 byteIdx;
  u8 *script;
  src = *((u8 **) (a + 0xAC));
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  *((u32 *) (a + 0x38)) = (u32) sprite;
  allocWorkSlot(a, 0, 0x30, 0);
  work = *((u8 **) (a + 0x3C));
  if (work == 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  stateTail = work + 0x1C;
  *((u32 *) (work + 8)) = *((u32 *) (a + 0x24));
  *((u32 *) (a + 0x24)) = (u32) sub_0809324C;
  {
    s16 *p = *((s16 **) (src + 4));
    *((u32 *) (work + 0xC)) = (u32) (((s32) p[0]) << 16);
    *((u32 *) (work + 0x10)) = (u32) (((s32) p[1]) << 16);
  }
  workspace = gMainWorkspace;
  offset = 0x18C2;
  {
    u8 *flagPtr = workspace + offset;
    u16 flags = inline_fn(sprite) | inline_fn(flagPtr);
    zero = 0;
    *((u16 *) sprite) = flags;
  }
  *((u32 *) (sprite + 0x1C)) = 0x8000000C;
  coordTable = gCameraState;
  offset -= 0x1A;
  {
    u8 *roomIndex = workspace + offset;
    offset = (((u32) (*roomIndex)) + 1) * 0x40;
    coordXPtr = coordTable + 0x1278;
    __repair_phase_offset = *((u32 *) (coordXPtr + offset));
    *((u32 *) (sprite + 0x14)) = (*((u32 *) (work + 0xC))) - ((__repair_phase_offset + 0x8000) & 0xFFFF0000);
    offset = (((u32) (*roomIndex)) + 1) * 0x40;
    coordTable += 0x127C;
    yAdj = *((u32 *) (coordTable + offset));
    offset = (yAdj + 0xFFFF8000) & 0xFFFF0000;
    diffY = (*((u32 *) (work + 0x10))) - offset;
    *((u32 *) (sprite + 0x18)) = diffY;
  }
  check = sub_080932F8(diffY);
  *((u32 *) work) = (u32) check;
  if (check < 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  {
    u16 *q = *((u16 **) (src + 4));
    *((u32 *) (work + 0x18)) = (u32) (D_08100698 + (((u32) q[3]) * 12));
  }
  sub_0801131C(sprite, stateTail, (void *) (D_08100648 + (check * 12)));
  obj = sub_08015914();
  *((u32 *) (work + 4)) = (u32) obj;
  if (obj == 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  ((struct TrackerFields2 *) obj)->f1 = 7;
  ((struct TrackerFields2 *) (*((u32 *) (work + 4))))->f2 = (u16) zero;
  ((struct TrackerFields2 *) (*((u32 *) (work + 4))))->f4 = (u16) ((s16 **) (src + 4))[0][0];
  ((struct TrackerFields2 *) (*((u32 *) (work + 4))))->f6 = (u16) (((s16 **) (src + 4))[0][1] - 0x1F);
  ((struct TrackerFields2 *) (*((u32 *) (work + 4))))->f8 = 8;
  ((struct TrackerFields2 *) (*((u32 *) (work + 4))))->fA = 0x28;
  ((struct TrackerFields2 *) (*((u32 *) (work + 4))))->fC = (u32) a;
  *((u16 *) (work + 0x14)) = 0;
  *((u16 *) (work + 0x16)) = 0;
  *((u32 *) (a + 0x9C)) = (u32) sub_08093274;
  *((u16 *) (a + 2)) |= 0x1000;
  entry = (u8 *) ((((u32) (*((s16 *) (a + 0x22)))) * 2) + ((u32) a));
  do
  {
  }
  while (0);
  zero = 0x22;
  *((u8 *) (entry + 0x19)) = 0;
  callbacks = (u8 *) 0x08671BB0;
  startScriptStep(a + 0x18, a + zero, *((s32 *) callbacks));
  entry_b1 = (u8 *) ((((u32) (*((s16 *) (a + zero)))) * 2) + ((u32) a));
  *((u8 *) (entry_b1 + 0x19)) = (*((u8 *) (entry_b1 + 0x19))) + 1;
  byteIdx = (*((s16 *) (a + zero))) * 2;
  script = a + 0x18;
  new_var = a + 0x14;
  command = *((u8 *) (((u32) script) + ((u32) byteIdx)));
  sub_080C31E0((s32) a, *((u32 *) ((*((u32 *) new_var)) + (command * 4))));
}
