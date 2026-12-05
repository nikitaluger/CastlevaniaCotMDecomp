extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08096F5C(void);
extern void *allocMotionTracker(void);
extern void initSpriteGraphics(s32, s32, s32);
extern void sub_08096EB8(void *);
extern void sub_08096ED8(void *);
extern s32 _call_via_r1(s32, s32);
extern s32 startScriptStep(s32, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 D_08100B64[];
extern u8 D_080B0B64[];
extern s32 gScriptCmdCallbackTable;
void sub_0809689C(u8 *entity)
{
  u32 off;
  u8 *source;
  u8 *sprite;
  u8 *state;
  u8 *animTrack;
  s32 result;
  s32 effectResult;
  s32 zero;
  u8 *scrollTable;
  u8 *flagPtr;
  u8 *frameCounterPtr;
  u8 *frameCounterPtr_w1;
  u8 *scrollXRow;
  u32 scrollRow;
  u32 scrollRow_w1;
  
  u32 scrollYRaw;
  s32 slot_w1;
  s32 slot_w2;
  u8 command;
  source = *((u8 **) (entity + 0xAC));
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  *((u8 **) (entity + 0x38)) = sprite;
  allocWorkSlot(entity, 0, 0x2C, 0);
  state = *((u8 **) (entity + 0x3C));
  if (state == 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  animTrack = state + 0x18;
  *((u32 *) (state + 8)) = *((u32 *) (entity + 0x24));
  *((u32 *) (entity + 0x24)) = (u32) sub_08096EB8;
  {
    s16 *src;
    src = *((s16 **) (source + 4));
    *((u32 *) (state + 0xC)) = ((s32) src[0]) << 16;
    *((u32 *) (state + 0x10)) = ((s32) src[1]) << 16;
  }
  {
    u8 *ws;
    
    ws = gMainWorkspace;
    { off = 0x18C2; }
 { flagPtr = off + ws; }
    {
      u16 flags;
      frameCounterPtr = (void *) (*((u16 *) sprite)); flags = (u32) frameCounterPtr | (*((u16 *) flagPtr));
      zero = 0;
      *((u16 *) sprite) = flags;
    }
    *((u32 *) (sprite + 0x1C)) = 0x8000000C;
    scrollTable = gCameraState;
    do { { off -= 0x1A; } } while (0);
    frameCounterPtr_w1 = off + ws;
  }
  scrollRow = ((*((u8 *) frameCounterPtr_w1)) + 1) * 0x40;
  scrollXRow = scrollTable + 0x1278;
  off = *((u32 *) (scrollXRow + scrollRow));
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (state + 0xC))) - ((off + 0x8000) & 0xFFFF0000);
  scrollRow_w1 = ((*((u8 *) frameCounterPtr_w1)) + 1) * 0x40;
  scrollTable += 0x127C;
  scrollYRaw = *((u32 *) (scrollTable + scrollRow_w1));
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (state + 0x10))) - ((scrollYRaw + 0xFFFF8000) & 0xFFFF0000);
  result = sub_08096F5C();
  *((u32 *) state) = result;
  if (result < 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  {
    initSpriteGraphics((s32) sprite, (s32) animTrack, (s32) D_08100B64);
  }
  effectResult = (s32) allocMotionTracker();
  *((u32 *) (state + 4)) = effectResult;
  if (effectResult == 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  main:
  *((u8 *) ((*((u32 *) (state + 4))) + 1)) = 7;

  *((u16 *) ((*((volatile u32 *) (state + 4))) + 2)) = (u16) zero;
  *((u16 *) ((*((volatile u32 *) (state + 4))) + 4)) = (u16) ((s16 *) (*((volatile u32 *) (source + 4))))[0];
  *((u16 *) ((*((volatile u32 *) (state + 4))) + 6)) = ((u16) ((s16 *) (*((volatile u32 *) (source + 4))))[1]) + 1;
  *((u16 *) ((*((volatile u32 *) (state + 4))) + 8)) = 8;
  *((u16 *) ((*((volatile u32 *) (state + 4))) + 0xA)) = 0x30;
  *((u32 *) ((*((volatile u32 *) (state + 4))) + 0xC)) = (u32) entity;
  *((u16 *) (state + 0x14)) = (u16) zero;
  *((u16 *) (state + 0x16)) = (u16) zero;
  *((u32 *) (entity + 0x9C)) = (u32) sub_08096ED8;
  *((u16 *) (entity + 2)) |= 0x80 << 5;
  zero = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (zero * 2))) = 0;
  {
    s32 *callbacks;
    callbacks = &gScriptCmdCallbackTable;
    startScriptStep((s32) (entity + 0x18), (s32) (entity + 0x22), *callbacks);
  }
  slot_w1 = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (slot_w1 * 2))) += 1;
  {
    u8 *stepStream;
    stepStream = entity + 0x18;
    slot_w2 = *((s16 *) (entity + 0x22));
    command = *((u8 *) (stepStream + (slot_w2 << 1)));
    _call_via_r1((s32) entity, *((u32 *) ((*((u32 *) (entity + 0x14))) + (command * 4))));
  }
}
