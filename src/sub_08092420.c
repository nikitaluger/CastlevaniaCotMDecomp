extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *entity, s32 heapId, s32 size, s32 slot);
extern s32 sub_0809295C(void);
extern u8 *sub_08015914(void);
extern void initSpriteGraphics(s32, s32, s32);
extern void setAnimationFrame(s32, s32, s32, s32);
extern void sub_080C31E0(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080928FC(void);
extern void sub_0809291C(void);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u8 D_08100630[];
extern u8 D_0810063C[];
extern u8 gScriptCallbackTable[];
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
void sub_08092420(u8 *a)
{
  short zero;
  u8 *animTrack;
  u8 *obj;
  u8 *sprite;
  u8 *src_1;
  u8 *src_2;
  u8 *state;
  s32 check;
  u32 offset;
  u8 *workspace;
  u8 *coordTable;
  u8 *coordXPtr;
  u32 coordIdx;
  u8 *new_var;
  u32 yAdj;
  s32 diffY;
  u8 command;
  u8 *entry;
  u8 *entry_b1;
  s32 byteIdx;
  u8 *script;
  do { do { do { src_1 = *((u8 **) (a + 0xAC)); } while (0); } while (0); } while (0);
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  *((u32 *) (a + 0x38)) = (u32) sprite;
  allocWorkSlot(a, 0, 0x38, 0);
  state = *((u8 **) (a + 0x3C));
  if (state == 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  animTrack = state + 0x24;
  *((u32 *) (state + 0x1C)) = *((u32 *) (a + 0x24));
  *((u32 *) (a + 0x24)) = ((u32) sub_080928FC) + 1;
  {
    s16 *p;
    p = *((s16 **) (src_1 + 4));
    *((u32 *) (state + 4)) = (u32) (((s32) p[0]) << 16);
    *((u32 *) (state + 8)) = (u32) (((s32) p[1]) << 16);
  }
  workspace = gMainWorkspace;
  {
    u8 *flagPtr;
    u16 flags;
    flagPtr = gMainWorkspace + 0x18C2;
    flags = (*((u16 *) sprite)) | (*((u16 *) flagPtr));
    zero = 0;
    *((u16 *) sprite) = (*((u16 *) sprite)) | (*((u16 *) flagPtr));
  }
  *((u32 *) (sprite + 0x1C)) = 0x8000000C;
  coordTable = gCameraState;
  offset = 0x18C2;
  offset -= 0x1A;
  {
    u8 *roomIndex;
    roomIndex = workspace + offset;
    coordIdx = (((u32) (*roomIndex)) + 1) * 0x40;
    coordXPtr = coordTable + 0x1278;
    offset = *((u32 *) (coordXPtr + coordIdx));
    new_var = state + 4;
    *((u32 *) (sprite + 0x14)) = (*((u32 *) new_var)) - ((offset + 0x8000) & 0xFFFF0000);
    coordIdx = (((u32) (*roomIndex)) + 1) * 0x40;
    coordTable += 0x127C;
    yAdj = *((u32 *) (coordTable + coordIdx));
    diffY = (*((u32 *) (state + 8))) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
    *((u32 *) (sprite + 0x18)) = diffY;
  }
  check = sub_0809295C();
  *((u32 *) state) = check;
  if (check < 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  obj = sub_08015914();
  *((u32 *) (state + 0x20)) = (u32) obj;
  if (obj == 0)
  {
    sub_080C31E0((s32) a, *((u32 *) (a + 0x24)));
    return;
  }
  ((struct TrackerFields2 *) obj)->f1 = 7;
  ((struct TrackerFields2 *) (*((u32 *) (state + 0x20))))->f2 = (u16) zero;
  ((struct TrackerFields2 *) (*((u32 *) (state + 0x20))))->f4 = *((u16 *) (*((u32 *) (src_1 + 4))));
  do
  {
    ((struct TrackerFields2 *) (*((u32 *) (state + 0x20))))->f6 = (*((u16 *) ((*((u32 *) (src_1 + 4))) + 2))) + 1;
    ((struct TrackerFields2 *) (*((u32 *) (state + 0x20))))->f8 = 0x10;
    ((struct TrackerFields2 *) (*((u32 *) (state + 0x20))))->fA = 0xC;
    ((struct TrackerFields2 *) (*((u32 *) (state + 0x20))))->fC = (u32) a;
    *((u16 *) (state + 0xC)) = zero;
    *((u16 *) (state + 0xE)) = zero;
    *((u16 *) (state + 0x10)) = zero;
    *((u32 *) (state + 0x14)) = *((u32 *) (state + 8));
    *((u32 *) (state + 0x18)) = *((u32 *) (state + 8));
    do
    {
      initSpriteGraphics((s32) sprite, (s32) animTrack, (s32) (D_08100630 + ((*((u32 *) state)) * 12)));
    }
    while (0);
  }
  while (0);
  {
    u8 *frameTable;
    frameTable = D_0810063C;
    setAnimationFrame((s32) sprite, (s32) animTrack, *((s16 *) (frameTable + ((*((u32 *) state)) * 4))), 0);
  }
  *((u32 *) (a + 0x9C)) = ((u32) sub_0809291C) + 1;
  *((u16 *) (a + 2)) |= 0x1000;
  entry = (u8 *) ((((u32) (*((s16 *) (a + 0x22)))) * 2) + ((u32) a));
  *((u8 *) (entry + 0x19)) = 0;
  src_2 = (u8 *) gScriptCallbackTable;
  invokeScriptStep(a + 0x18, a + 0x22, *((s32 *) src_2));
  entry_b1 = (u8 *) ((((u32) (*((s16 *) (a + 0x22)))) * 2) + ((u32) a));
  *((u8 *) (entry_b1 + 0x19)) = (*((u8 *) (entry_b1 + 0x19))) + 1;
  byteIdx = (*((s16 *) (a + 0x22))) * 2;
  script = a + 0x18;
  command = *((u8 *) (((u32) script) + ((u32) byteIdx)));
  sub_080C31E0((s32) a, *((u32 *) ((*((u32 *) (a + 0x14))) + (command * 4))));
}
