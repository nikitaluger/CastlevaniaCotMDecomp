extern s32 isOutsideCameraBounds(s32, s32);
extern void sub_080C31E0(void *, void *);
extern void advanceMotion(void *, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u32 D_0866FAC4[];

/* Entity reaction update: set the visibility flag from an off-screen test,
 * dispatch the current script step, and when not hidden copy the entity's
 * position into its work state and convert it to camera-relative coordinates. */
/* Run one script step of a tracked-behavior sprite: flag the target off-screen from a camera-bounds test, dispatch the step through the thread's handler table, and, unless disabled, copy world coordinates into the behavior work state and convert them to camera-relative screen coordinates. */ void updateBasicTrackedBehaviorSpriteAlt(u8 *entity)
{
    u8 *target;
    u8 *state;
    u8 *stateField48;
    u8 *scriptSlot;
    s32 checkResult;
    u8 *targetObj;
    u8 *coordTable;
    u8 *coordXPtr;
    u8 *roomIndex;
    u32 opcode;
    u32 xOffset;
    u32 yOffset;
    int tableIdx;
    u32 slotOffset;
    u8 *scriptBase;
    s32 opcodeOffset;
    u16 flags;
    u32 mask8000;
    u16 disableFlag;
    u32 highMask;
    u16 *secondAttrPtr;

    target = *(u8 **)(entity + 0x38);
    state = *(u8 **)(entity + 0x3C);
    stateField48 = state + 0x48;
    checkResult = isOutsideCameraBounds(*(s32 *)(state + 8), *(s32 *)(state + 0xC));
    if (checkResult == 1) {
        targetObj = *(u8 **)(stateField48 + 4);
        *(u8 *)(targetObj + 1) = 0;
        flags = *(u8 *)(target + 0x2A);
        *(u8 *)(target + 0x2A) = (u8)(flags & 0xBF);
    } else {
        targetObj = *(u8 **)(stateField48 + 4);
        *(u8 *)(targetObj + 1) = 1;
        flags = *(u8 *)(target + 0x2A);
        *(u8 *)(target + 0x2A) = (u8)(flags | 0x40);
    }
    *(u32 *)(entity + 0x14) = (u32)D_0866FAC4;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    slotOffset = (u32)(*(s16 *)(entity + 0x22)) * 2;
    scriptSlot = (u8 *)(slotOffset + (u32)entity);
    *(u8 *)(scriptSlot + 0x19) = *(u8 *)(scriptSlot + 0x19) + 1;
    opcodeOffset = *(s16 *)(entity + 0x22) * 2;
    scriptBase = entity;
    scriptBase += 0x18;
    opcode = *(u8 *)((u32)scriptBase + (u32)opcodeOffset);
    sub_080C31E0(entity, (void *)*(u32 *)(*(u32 *)(entity + 0x14) + opcode * 4));
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
    flags = *(u16 *)(entity + 2);
    mask8000 = 0x8000;
    disableFlag = (u16)(mask8000 & flags);
    if (!disableFlag) {
        *(u16 *)(*(u8 **)(stateField48 + 4) + 4) = *(u16 *)(state + 0xA);
        secondAttrPtr = (u16 *)(*(u8 **)(stateField48 + 4) + 6);
        highMask = 0xFFFF0000;
        *secondAttrPtr = *(u16 *)(state + 0xE) + 1;
        *(u32 *)(stateField48 + 0x14) = *(u32 *)(state + 8);
        *(u32 *)(stateField48 + 0x18) = *(u32 *)(state + 0xC);
        *(u16 *)(stateField48 + 0x1C) = disableFlag;
        advanceMotion(state, 0);
        coordTable = gCameraState;
        roomIndex = gMainWorkspace;
        roomIndex += 0x18A8;
        tableIdx = ((u32)*roomIndex + 1) * 0x40;
        coordXPtr = coordTable + 0x1278;
        xOffset = *(u32 *)(coordXPtr + tableIdx);
        *(u32 *)(target + 0x14) = *(u32 *)(stateField48 + 0x14) - ((xOffset + mask8000) & highMask);
        tableIdx = ((u32)*roomIndex + 1) * 0x40;
        coordTable += 0x127C;
        yOffset = *(u32 *)(coordTable + tableIdx);
        *(u32 *)(target + 0x18) = *(u32 *)(stateField48 + 0x18) - ((yOffset + 0xFFFF8000) & highMask);
    }
}
