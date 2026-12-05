extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *entity, s32 heapId, s32 size, s32 slot);
extern s32 sub_08097A48(void);
extern s32 allocMotionTracker(void);
extern void initSpriteGraphics(s32, s32, s32);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080979A4(void *);
extern void sub_080979C4(void *);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];

struct TrackerFields2 {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u32 fC;
};

void sub_08097294(u8 *entity)
{
int __repair_literal;

    u8 *src;
    u8 *sprite;
    u8 *state;
    u8 *animTrack;
    s32 result;
    s32 effectResult;
    u32 offset;
    u8 *workspace;
    u8 *coordTable;
   u32 coordIdx;
    u32 yAdj;
    s32 diffY;
    u8 zero;
    s32 command;
    u8 *stepStream;
    u8 *entry;
    u8 *entry_b1;
    u8 *callbacks;

    src = *((u8 **) (entity + 0xAC));
    sprite = allocSpriteObject();
    if (sprite == 0) {
        sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
        return;
    }
    *((u32 *) (entity + 0x38)) = (u32)sprite;
    allocWorkSlot(entity, 0, 0x30, 0);
    state = *((u8 **) (entity + 0x3C));
    if (state == 0) {
        sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
        return;
    }
    animTrack = state + 0x1C;
    *((u32 *) (state + 8)) = *((u32 *) (entity + 0x24));
    *((u32 *) (entity + 0x24)) = ((u32) sub_080979A4) + 1;
    {
        s16 *p;
        s16 *q;
        p = *((s16 **) (src + 4));
        q = p + 1;
        *((u32 *) (state + 0xC)) = (u32)((s32)*p << 16);
        *((u32 *) (state + 0x10)) = (u32)((s32)*q << 16);
    }
    workspace = gMainWorkspace;
    offset = 0x18C2;
    {
        u8 *flagPtr;
        u16 flags;
        flagPtr = workspace + offset;
        coordIdx = *(u16 *)sprite; flags = coordIdx | *(u16 *)flagPtr;
        zero = 0;
        *(u16 *)sprite = flags;
    }
    *((u32 *) (sprite + 0x1C)) = 0x8000000C;
    coordTable = gCameraState;
    offset -= 0x1A;
    {
        u8 *roomIndex;
        roomIndex = workspace + offset;
        coordIdx = ((u32)*roomIndex + 1) * 0x40;
        {
            u8 *coordXPtr;
            coordXPtr = coordTable + 0x1278;
            offset = *(u32 *)(coordXPtr + coordIdx);
            *((u32 *) (sprite + 0x14)) = *((u32 *) (state + 0xC)) - ((offset + 0x8000) & 0xFFFF0000);
        }
        coordIdx = ((u32)*roomIndex + 1) * 0x40;
        coordTable += 0x127C;
        yAdj = *(u32 *)(coordTable + coordIdx);
        diffY = *((u32 *) (state + 0x10)) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
        *((u32 *) (sprite + 0x18)) = diffY;
    }
    result = sub_08097A48();
    *((u32 *) state) = result;
    if (result < 0) {
        sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
        return;
    }
    { initSpriteGraphics((s32)sprite, (s32)animTrack, ((s32)0x08100B80) + (result * 12)); }
    effectResult = allocMotionTracker();
    *((u32 *) (state + 4)) = effectResult;
    if (effectResult == 0) {
        sub_080C31E0(entity, *((u32 *) (entity + 0x24)));
        return;
    }
    {
        u8 *obj;
        obj = (u8 *)effectResult;
        ((struct TrackerFields2 *)obj)->f1 = 7;
        ((struct TrackerFields2 *)(*(u32 *)(state + 4)))->f2 = (u16)zero;
        ((struct TrackerFields2 *)(*(u32 *)(state + 4)))->f4 = (u16)((s16 **)(src + 4))[0][0];
        ((struct TrackerFields2 *)(*(u32 *)(state + 4)))->f6 = (u16)(((s16 **)(src + 4))[0][1] - 0x1F);
        ((struct TrackerFields2 *)(*(u32 *)(state + 4)))->f8 = 8;
        ((struct TrackerFields2 *)(*(u32 *)(state + 4)))->fA = 0x28;
        ((struct TrackerFields2 *)(*(u32 *)(state + 4)))->fC = (u32)entity;
    }
    *((u16 *) (state + 0x14)) = (u16)zero;
    *((u16 *) (state + 0x16)) = (u16)zero;
    *((u16 *) (state + 0x18)) = (u16)zero;
    *((u32 *) (entity + 0x9C)) = ((u32) sub_080979C4) + 1;
    *((u16 *) (entity + 2)) |= 0x1000;
    entry = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *((u8 *)(entry + 0x19)) = (u8)zero;
    callbacks = (u8 *)0x08671BB0;
    sub_080C31E4(entity + 0x18, entity + 0x22, *(s32 *)callbacks);
    entry_b1 = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *((u8 *)(entry_b1 + 0x19)) = *((u8 *)(entry_b1 + 0x19)) + 1;
    stepStream = entity + 0x18;
__repair_literal = 2;

    command = *(u8 *)((u32)stepStream + (u32)(*(s16 *)(entity + 0x22) * __repair_literal));
    sub_080C31E0(entity, *((u32 *) ((*((u32 *) (entity + 0x14))) + (command * 4))));
}
