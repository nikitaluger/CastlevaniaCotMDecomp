/* Entity reaction: handles a check result by setting a movement byte and a target
 * flag, dispatches a message from the entity's per-state table, then aligns the
 * target to the current room's coordinate table. */
extern s32 isOutsideCameraBounds(s32, s32);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 D_0866FA30[];

struct TargetFlags { u8 flag; };

/* Handles a scripted entity step: checks camera bounds, updates target flags/movement, dispatches a handler from the step table, then aligns target to room scroll. */ void handleScriptedEntityCameraCheck(u8 *entity) {
    u8 *target;
    u8 *work;
    u8 *trackerBase;
    s32 outOfBounds;
    u8 *stepEntry;
    u8 *camera;
    u8 *scrollXPtr;
    u8 *frameCounter;
    u32 scrollOffset;
    u32 scrollX;
    u32 scrollY;
    u32 handlerIndex;
    u8 *stepBytes;
    s32 stepByteOffset;

    target = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    trackerBase = work + 0x34;
    outOfBounds = isOutsideCameraBounds(*(s32 *)(work + 0x8), *(s32 *)(work + 0xC));
    if (outOfBounds == 1) {
        *(u8 *)(*(u8 **)(trackerBase + 4) + 1) = 0;
        ((struct TargetFlags *)(target + 0x2A))->flag &= 0xBF;
        if (*(u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity + 0x1A) == 0) {
            return;
        }
    } else {
        *(u8 *)(*(u8 **)(trackerBase + 4) + 1) = 7;
        ((struct TargetFlags *)(target + 0x2A))->flag |= 0x40;
    }
    *(u32 *)(entity + 0x14) = (u32)D_0866FA30;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    stepEntry = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *(u8 *)(stepEntry + 0x19) = *(u8 *)(stepEntry + 0x19) + 1;
    stepByteOffset = *(s16 *)(entity + 0x22) * 2;
    stepBytes = entity;
    stepBytes += 0x18;
    handlerIndex = *(u8 *)((u32)stepBytes + (u32)stepByteOffset);
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + handlerIndex * 4));
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;

    if ((*(u16 *)(entity + 2) & 0x8000) == 0) {
        camera = gCameraState;
        frameCounter = gMainWorkspace;
        frameCounter += 0x18A8;
        scrollOffset = ((u32)*frameCounter + 1) * 0x40;
        scrollXPtr = camera + 0x1278;
        scrollX = *(u32 *)(scrollXPtr + scrollOffset);
        *(u32 *)(target + 0x14) = *(u32 *)(work + 0x8) - ((scrollX + 0x8000) & 0xFFFF0000);
        scrollOffset = ((u32)*frameCounter + 1) * 0x40;
        camera += 0x127C;
        scrollY = *(u32 *)(camera + scrollOffset);
        *(u32 *)(target + 0x18) = *(u32 *)(work + 0xC) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
    }
}
