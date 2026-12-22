extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08096F5C(void);
extern void *allocMotionTracker(void);
extern void initSpriteGraphics(s32, s32, s32);
extern void sub_08096EB8(void *);
extern void sub_08096ED8(void *);
extern s32 _call_via_r1(s32, s32);
extern s32 invokeScriptStep(s32, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 D_08100B64[];
extern u8 D_080B0B64[];
extern s32 gScriptCallbackTable;
/**
 * Constructor for a scripted entity: allocates its sprite and work state, positions it relative to the
 * camera scroll, initialises graphics and a motion tracker, then executes the entity's first script
 * command.
 */
void initActorEntity(u8 *entity)
{
  u32 scratch;
  u8 *config;
  u8 *sprite;
  u8 *state;
  u8 *animTrack;
  s32 gfxResult;
  s32 motion;
  s32 zero;
  u8 *scrollBase;
  u8 *gameFlags;
  u8 *spriteAttr;
  u8 *scrollIndexPtr;
  u8 *scrollXTable;
  u32 scrollRow;
  u32 scrollRow2;
  u32 scrollY;
  s32 stepSlot;
  s32 stepSlot2;
  u8 command;
  config = *((u8 **) (entity + 0xAC));
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  *((u8 **) (entity + 0x38)) = sprite;
  scratch = 0x18C2;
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
    src = *((s16 **) (config + 4));
    *((u32 *) (state + 0xC)) = ((s32) src[0]) << 16;
    *((u32 *) (state + 0x10)) = ((s32) src[1]) << 16;
  }
  {
    u8 *ws;
    ws = gMainWorkspace;
    {
    }
    {
      gameFlags = scratch + ws;
    }
    {
      u16 flags;
      spriteAttr = (void *) (*((u16 *) sprite));
      flags = ((u32) spriteAttr) | (*((u16 *) gameFlags));
      zero = 0;
      *((u16 *) sprite) = flags;
    }
    *((u32 *) (sprite + 0x1C)) = 0x8000000C;
    scrollBase = gCameraState;
    do
    {
      {
        scratch -= 0x1A;
      }
    }
    while (0);
    scrollIndexPtr = scratch + ws;
  }
  scrollRow = ((*((u8 *) scrollIndexPtr)) + 1) * 0x40;
  scrollXTable = scrollBase + 0x1278;
  scratch = *((u32 *) (scrollXTable + scrollRow));
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (state + 0xC))) - ((scratch + 0x8000) & 0xFFFF0000);
  scrollRow2 = ((*((u8 *) scrollIndexPtr)) + 1) * 0x40;
  scrollBase += 0x127C;
  scrollY = *((u32 *) (scrollBase + scrollRow2));
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (state + 0x10))) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
  gfxResult = sub_08096F5C();
  *((u32 *) state) = gfxResult;
  if (gfxResult < 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  {
    initSpriteGraphics((s32) sprite, (s32) animTrack, (s32) D_08100B64);
  }
  motion = (s32) allocMotionTracker();
  *((u32 *) (state + 4)) = motion;
  if (motion == 0)
  {
    _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  main:
  *((u8 *) ((*((u32 *) (state + 4))) + 1)) = 7;

  *((u16 *) ((*((volatile u32 *) (state + 4))) + 2)) = (u16) zero;
  *((u16 *) ((*((volatile u32 *) (state + 4))) + 4)) = (u16) ((s16 *) (*((volatile u32 *) (config + 4))))[0];
  *((u16 *) ((*((volatile u32 *) (state + 4))) + 6)) = ((u16) ((s16 *) (*((volatile u32 *) (config + 4))))[1]) + 1;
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
    callbacks = &gScriptCallbackTable;
    invokeScriptStep((s32) (entity + 0x18), (s32) (entity + 0x22), *callbacks);
  }
  stepSlot = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (stepSlot * 2))) += 1;
  {
    u8 *stepStream;
    stepStream = entity + 0x18;
    stepSlot2 = *((s16 *) (entity + 0x22));
    command = *((u8 *) (stepStream + (stepSlot2 << 1)));
    _call_via_r1((s32) entity, *((u32 *) ((*((u32 *) (entity + 0x14))) + (command * 4))));
  }
}
