extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *entity, s32 heapId, s32 size, s32 slot);
extern void sub_080C31E0(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u8 *sub_08015914(void);
extern void sub_0809324C(void *);
extern void sub_08093274(void *);
extern void sub_0801131C(void *, void *, void *);
extern s32 getStateGroupIndex(s32);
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
inline static u16 readU16(u8 *arg0)
{
  return *((u16 *) arg0);
}

/**
 * Spawns the scripted entity's tracked sprite: allocates the sprite and its
 * 0x30-byte work slot, saves the entity's handler and installs the tracker
 * cleanup, converts the descriptor's point into screen coordinates using the
 * room offset table, picks the animation entry for the current scene, and
 * fills the motion tracker. Finally it advances and dispatches the entity's
 * current script step. Any allocation failure falls back to the saved handler.
 */
void spawnTrackedRoomSprite(u8 *entity)
{
  u8 *config;
  u8 *sprite;
  u8 *state;
  u8 *stateTail;
  u8 *tracker;
  s32 animIndex;
  short zero;
  u32 offset;
  u32 __repair_phase_offset;
  u8 *scriptTablePtr;
  u8 *workspace;
  u8 *coordTable;
  u8 *coordXPtr;
  u32 phaseY;
  s32 spriteY;
  u8 command;
  u8 *callbackTable;
  u8 *stepEntry;
  u8 *stepEntry2;
  s32 byteIdx;
  u8 *scriptPtr;
  config = *((u8 **) (entity + 0xAC));
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    sub_080C31E0((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  *((u32 *) (entity + 0x38)) = (u32) sprite;
  allocWorkSlot(entity, 0, 0x30, 0);
  state = *((u8 **) (entity + 0x3C));
  if (state == 0)
  {
    sub_080C31E0((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  stateTail = state + 0x1C;
  *((u32 *) (state + 8)) = *((u32 *) (entity + 0x24));
  *((u32 *) (entity + 0x24)) = (u32) sub_0809324C;
  {
    s16 *p = *((s16 **) (config + 4));
    *((u32 *) (state + 0xC)) = (u32) (((s32) p[0]) << 16);
    *((u32 *) (state + 0x10)) = (u32) (((s32) p[1]) << 16);
  }
  workspace = gMainWorkspace;
  offset = 0x18C2;
  {
    u8 *flagPtr = workspace + offset;
    u16 flags = readU16(sprite) | readU16(flagPtr);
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
    *((u32 *) (sprite + 0x14)) = (*((u32 *) (state + 0xC))) - ((__repair_phase_offset + 0x8000) & 0xFFFF0000);
    offset = (((u32) (*roomIndex)) + 1) * 0x40;
    coordTable += 0x127C;
    phaseY = *((u32 *) (coordTable + offset));
    offset = (phaseY + 0xFFFF8000) & 0xFFFF0000;
    spriteY = (*((u32 *) (state + 0x10))) - offset;
    *((u32 *) (sprite + 0x18)) = spriteY;
  }
  animIndex = getStateGroupIndex(spriteY);
  *((u32 *) state) = (u32) animIndex;
  if (animIndex < 0)
  {
    sub_080C31E0((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  {
    u16 *q = *((u16 **) (config + 4));
    *((u32 *) (state + 0x18)) = (u32) (D_08100698 + (((u32) q[3]) * 12));
  }
  sub_0801131C(sprite, stateTail, (void *) (D_08100648 + (animIndex * 12)));
  tracker = sub_08015914();
  *((u32 *) (state + 4)) = (u32) tracker;
  if (tracker == 0)
  {
    sub_080C31E0((s32) entity, *((u32 *) (entity + 0x24)));
    return;
  }
  ((struct TrackerFields2 *) tracker)->f1 = 7;
  ((struct TrackerFields2 *) (*((u32 *) (state + 4))))->f2 = (u16) zero;
  ((struct TrackerFields2 *) (*((u32 *) (state + 4))))->f4 = (u16) ((s16 **) (config + 4))[0][0];
  ((struct TrackerFields2 *) (*((u32 *) (state + 4))))->f6 = (u16) (((s16 **) (config + 4))[0][1] - 0x1F);
  ((struct TrackerFields2 *) (*((u32 *) (state + 4))))->f8 = 8;
  ((struct TrackerFields2 *) (*((u32 *) (state + 4))))->fA = 0x28;
  ((struct TrackerFields2 *) (*((u32 *) (state + 4))))->fC = (u32) entity;
  *((u16 *) (state + 0x14)) = 0;
  *((u16 *) (state + 0x16)) = 0;
  *((u32 *) (entity + 0x9C)) = (u32) sub_08093274;
  *((u16 *) (entity + 2)) |= 0x1000;
  stepEntry = (u8 *) ((((u32) (*((s16 *) (entity + 0x22)))) * 2) + ((u32) entity));
  do
  {
  }
  while (0);
  zero = 0x22;
  *((u8 *) (stepEntry + 0x19)) = 0;
  callbackTable = (u8 *) 0x08671BB0;
  invokeScriptStep(entity + 0x18, entity + zero, *((s32 *) callbackTable));
  stepEntry2 = (u8 *) ((((u32) (*((s16 *) (entity + zero)))) * 2) + ((u32) entity));
  *((u8 *) (stepEntry2 + 0x19)) = (*((u8 *) (stepEntry2 + 0x19))) + 1;
  byteIdx = (*((s16 *) (entity + zero))) * 2;
  scriptPtr = entity + 0x18;
  scriptTablePtr = entity + 0x14;
  command = *((u8 *) (((u32) scriptPtr) + ((u32) byteIdx)));
  sub_080C31E0((s32) entity, *((u32 *) ((*((u32 *) scriptTablePtr)) + (command * 4))));
}
