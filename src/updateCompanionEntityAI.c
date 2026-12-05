extern void updatePaletteBlocks(s32, void *);
extern void applyAngleSpawnOffset(s32, void *, void *, void *, s32);
extern void syncLinkedEntities(void *, void *, void *, void *);
extern void sub_0809C490(s32, void *, void *, void *);
extern void sub_080C31E0(void *, s32);

extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/*
 * Entity AI state update: rebuilds the sprite's pose flags, dispatches the
 * handler for the current script step, runs the attack/position helpers and
 * writes the entity's map-relative world position.
 */
/* Updates one companion entity for a frame: rebuilds the sprite's high pose bits from the animation state, dispatches the current script-step handler, runs the companion's spawn/sync/animation helpers, then writes the camera-relative screen position back to the sprite. */ void updateCompanionEntityAI(u8 *entity) {
    u8 *sprite;
    u8 *motion;
    u8 *animState;
    u8 *companionState;
    u8 *stepData;
    u32 layerOffset;
    u32 scrollX;
    u32 scrollY;
    u8 *cameraScrollTable;
    u8 *areaIndex;
    u8 *scrollXBase;
    u8 *scrollYBase;
    u32 areaIndexOffset;

    sprite = *(u8 **)(entity + 0x38);
    motion = *(u8 **)(entity + 0x3C);
    animState = motion + 0x34;
    companionState = motion + 0x48;

    *(u16 *)sprite = (*(u16 *)sprite & 0x0FFF) | ((*(u16 *)(motion + 0x22) + 8) << 12);
    *(u32 *)(entity + 0x14) = 0x0866FBA0;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    stepData = (u8 *)((s32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *(u8 *)(stepData + 0x19) = *(u8 *)(stepData + 0x19) + 1;

    {
        s32 stepIndex = *(s16 *)(entity + 0x22) * 2;
        u8 *stepTable = entity + 0x18;
        u8 stepByte = *(u8 *)((u32)stepTable + (u32)stepIndex);
        sub_080C31E0(entity, *(s32 *)(*(u8 **)(entity + 0x14) + stepByte * 4));
    }

    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;

    applyAngleSpawnOffset(*(s32 *)(companionState + 8), sprite, motion, animState, *(u16 *)(companionState + 0x24));
    syncLinkedEntities(motion + 0x54, sprite, motion, animState);
    sub_0809C490(*(s32 *)(companionState + 0x14), sprite, motion, animState);
    updatePaletteBlocks(3, sprite);

    cameraScrollTable = gCameraState;
    areaIndexOffset = 0x18A8;
    areaIndex = gMainWorkspace + areaIndexOffset;
    layerOffset = ((u32)*areaIndex + 1) * 0x40;
    scrollXBase = cameraScrollTable + 0x1278;
    scrollX = *(u32 *)(scrollXBase + layerOffset);
    *(u32 *)(sprite + 0x14) = *(u32 *)(motion + 8) - ((scrollX + 0x8000) & 0xFFFF0000);

    layerOffset = ((u32)*areaIndex + 1) * 0x40;
    scrollYBase = cameraScrollTable + 0x127C;
    scrollY = *(u32 *)(scrollYBase + layerOffset);
    *(u32 *)(sprite + 0x18) = *(u32 *)(motion + 0x0C) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
}
