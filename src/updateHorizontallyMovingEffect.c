extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void stepDelayTimer(void *, void *);
extern void cullOffscreenEntity(void *, void *);
extern void spawnEffectAt(s32, s32, s32);
extern void sub_080C31E0(void *, void *);
struct S_02025FF0
{
  u8 _pad0[0x10];
  s32 unk10;
  u8 _pad1[0x14ED - 0x14];
  u8 unk14ED;
  u8 _pad2[0x173A - 0x14EE];
  u8 unk173A;
  u8 _pad3[0x18A8 - 0x173B];
  u8 unk18A8;
  u8 _pad4[0x18C2 - 0x18A9];
  u16 unk18C2;
};
extern struct S_02025FF0 gMainWorkspace;
extern u8 gCameraState[];
inline s32 *inline_fn(u8 *base, int offset, u32 index)
{
  return (s32 *) ((base + offset) + index);
}

/* Updates a horizontally moving effect entity: accumulates its horizontal
 * velocity, moves the entity, spawns a secondary effect from the coordinate
 * tables when the target flag is set, and releases the owning object when
 * global state says it is done. */
/* Updates a horizontally moving effect entity: accumulates its horizontal velocity, moves the entity, spawns a secondary effect from the coordinate tables when the target flag is set, and releases the owning object when global state says it is done. */ void updateHorizontallyMovingEffect(u8 *owner)
{
    u8 *entity;
    u8 *state;
    u8 *stateBase;
    stateBase = *((u8 **)(owner + 0x6C));
    state = stateBase + 4;
    entity = *((u8 **)(owner + 0x38));
    if (applyAreaSpecialBehavior(owner, entity, state) > 0)
    {
        sub_080C31E0(owner, *((void **)(owner + 0x24)));
        return;
    }
    {
        s32 velX;
        s32 newX;
        velX = (*((s32 *)(state + 0x08))) + (*((s32 *)(state + 0x54)));
        *((s32 *)(state + 0x08)) = velX;
        newX = (*((s32 *)(entity + 0x14))) + velX;
        *((s32 *)(entity + 0x14)) = newX;
        {
            u8 *target = *((u8 **)(state + 0x2C));
            if (((*((u16 *)(target + 0x14))) & 1) && (!((*((u16 *)(target + 0x14))) & 2)))
            {
                u8 *coordTable = gCameraState;
                u8 *indexByte = (u8 *)(&gMainWorkspace);
                u8 *xCoordTable;
                u32 coordOffset;
                indexByte += 0x18A8;
                coordOffset = (((u32)(*indexByte)) + 1) * 0x40;
                xCoordTable = coordTable + 0x1278;
                spawnEffectAt(newX + (*((s32 *)(xCoordTable + coordOffset))), (*((s32 *)(entity + 0x18))) + (*inline_fn(coordTable, 0x127C, coordOffset)), 0);
                sub_080C31E0(owner, *((void **)(owner + 0x24)));
                return;
            }
        }
        *((u16 *)entity) = gMainWorkspace.unk18C2;
        stepDelayTimer(state + 0x1C, entity);
        if ((gMainWorkspace.unk173A == 0x1C) || ((gMainWorkspace.unk14ED == 0) && (gMainWorkspace.unk10 != 0)))
        {
            sub_080C31E0(owner, *((void **)(owner + 0x24)));
            return;
        }
        cullOffscreenEntity(owner, entity);
    }
}
