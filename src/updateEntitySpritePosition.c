extern void setSpriteFlipForDirection(void *, u32);
extern void forceAnimationFrame(void *, void *, s32, s32);
extern void advanceAnimTrack(void *, void *);

extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Copy the entity's motion coordinates into its sprite view, apply camera offset, set flip/flag bits, and advance the animation track. */ void updateEntitySpritePosition(void *entity)
{
    u8 *animIndexPtr;
    u8 *coordTable;
    void *view;
    u8 *motion;
    void *animTable;
    u32 z;

    view = *(void **)((u8 *)entity + 0x38);
    motion = *(u8 **)((u8 *)entity + 0x3C);
    animTable = (void *)(0x34 + (u32)motion);

    *(u32 *)(motion + 8) = *(u32 *)((u8 *)entity + 0x4C);
    *(u32 *)(motion + 0xC) = *(u32 *)((u8 *)entity + 0x5C);
    z = *(u32 *)((u8 *)entity + 0x6C);
    *(u32 *)(motion + 0x10) = z;

    setSpriteFlipForDirection(view, z);

    coordTable = gCameraState;
    animIndexPtr = gMainWorkspace;
    animIndexPtr += 0x18A8;

    {
        u32 coordIdx;
        u8 *baseX;
        u8 *baseY;

        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        baseX = coordTable + 0x1278;
        *(u32 *)((u8 *)view + 0x14) = *(u32 *)(motion + 8) - ((*(u32 *)(baseX + coordIdx) + 0x8000) & 0xFFFF0000);

        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        baseY = coordTable + 0x127C;
        *(u32 *)((u8 *)view + 0x18) = *(u32 *)(motion + 0xC) - ((*(u32 *)(baseY + coordIdx) + 0xFFFF8000) & 0xFFFF0000);
    }

    if (*(u8 *)((u8 *)entity + 0x80) != 0) {
        { u8 __n = 0x40 | *(u8 *)((u8 *)view + 0x2A); *(u8 *)((u8 *)view + 0x2A) = __n; }
    } else {
        *(u8 *)((u8 *)view + 0x2A) &= (u8)~0x40;
    }

    if (*(u8 *)((u8 *)entity + 0x7C) != 0 && (*(u8 *)animTable & 2) != 0) {
        *(u8 *)((u8 *)entity + 0x7C) = 0;
        forceAnimationFrame(view, animTable, 0x13, 0);
    }

    advanceAnimTrack(view, animTable);
}
