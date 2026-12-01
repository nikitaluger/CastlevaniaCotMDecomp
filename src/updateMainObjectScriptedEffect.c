extern void stepAnimationTrack(void *, void *);
extern s32 isOutsideCameraBounds(s32, s32);
extern s32 updateObjectDisplayState(void *, void *);
extern void updateFollowPlacement(void *);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

struct MainObjFlagByte { u8 flag; };

/* Update a camera-driven effect: refresh its visibility from the camera bounds,
   advance its command script when the animation helper allows it, then copy the
   state's world coordinates into the main object. */
/* Update a scripted main object: refresh camera visibility, advance its script when the display state is idle, then place the sprite at camera-relative world coordinates. */ void updateMainObjectScriptedEffect(u8 *entity) {
    u8 *sprite;
    u8 *work;
    u8 *animTrack;
    s32 isOffCamera;
    u8 *stepBytePtr;
    u8 *camera;
    u8 *scrollXBase;
    u8 *workspace;
    u32 scrollOffset;
    u32 scrollX;
    u32 scrollY;
    u32 scriptCmd;
    u8 *stepBase;
    s32 stepOffset;

    sprite = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    animTrack = work + 0x34;
    isOffCamera = isOutsideCameraBounds(*(s32 *)(work + 0x08), *(s32 *)(work + 0x0C));
    if (isOffCamera == 1) {
        ((struct MainObjFlagByte *)(sprite + 0x2A))->flag &= 0xBF;
    } else {
        ((struct MainObjFlagByte *)(sprite + 0x2A))->flag |= 0x40;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)(entity + 0x14) = 0x0866D5BC;
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
        stepBytePtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        *(u8 *)(stepBytePtr + 0x19) = *(u8 *)(stepBytePtr + 0x19) + 1;
        stepOffset = *(s16 *)(entity + 0x22) * 2;
        stepBase = entity;
        stepBase += 0x18;
        scriptCmd = *(u8 *)((u32)stepBase + (u32)stepOffset);
        sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + scriptCmd * 4));
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
        updateFollowPlacement(entity);
        if ((*(u16 *)(entity + 2) & 0x8000) != 0)
            return;
        stepAnimationTrack(sprite, animTrack);
    }
    camera = gCameraState;
    workspace = gMainWorkspace;
    workspace += 0x18A8;
    scrollOffset = ((u32)*workspace + 1) * 0x40;
    scrollXBase = camera + 0x1278;
    scrollX = *(u32 *)(scrollXBase + scrollOffset);
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0x08) - ((scrollX + 0x8000) & 0xFFFF0000);
    scrollOffset = ((u32)*workspace + 1) * 0x40;
    camera += 0x127C;
    scrollY = *(u32 *)(camera + scrollOffset);
    *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0x0C) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
}
