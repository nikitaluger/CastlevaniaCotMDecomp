extern void stepAnimationTrack(void *, void *);
extern s32 isOutsideCameraBounds(s32, s32);
extern s32 updateObjectDisplayState(void *, void *);
extern void syncFollowerToCarrier(void *);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

struct MainObjFlagByte { u8 flag; };

/* Update a camera-driven effect: refresh its visibility from the camera bounds,
   advance its command script when the animation helper allows it, then copy the
   state's world coordinates into the main object. */
/* Update a kind-87 camera-driven effect: toggle sprite visibility from camera bounds, dispatch its script step when the display state allows, then place the sprite at the work's world position relative to the camera scroll. */ void updateKind87EffectScript(u8 *entity) {
    u8 *sprite;
    u8 *work;
    u8 *animTrack;
    s32 offCamera;
    u8 *scriptBytePtr;
    u8 *cameraState;
    u8 *scrollXPtr;
    u8 *workspace;
    u32 scrollIndex;
    u32 scrollX;
    u32 scrollY;
    u32 command;
    u8 *scriptBase;
    s32 scriptOffset;

    sprite = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    animTrack = work + 0x34;
    offCamera = isOutsideCameraBounds(*(s32 *)(work + 0x08), *(s32 *)(work + 0x0C));
    if (offCamera == 1) {
        ((struct MainObjFlagByte *)(sprite + 0x2A))->flag &= 0xBF;
    } else {
        ((struct MainObjFlagByte *)(sprite + 0x2A))->flag |= 0x40;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)(entity + 0x14) = 0x0866D6CC;
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
        scriptBytePtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        *(u8 *)(scriptBytePtr + 0x19) = *(u8 *)(scriptBytePtr + 0x19) + 1;
        scriptOffset = *(s16 *)(entity + 0x22) * 2;
        scriptBase = entity;
        scriptBase += 0x18;
        command = *(u8 *)((u32)scriptBase + (u32)scriptOffset);
        sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + command * 4));
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
        syncFollowerToCarrier(entity);
        if ((*(u16 *)(entity + 2) & 0x8000) != 0)
            return;
        stepAnimationTrack(sprite, animTrack);
    }
    cameraState = gCameraState;
    workspace = gMainWorkspace;
    workspace += 0x18A8;
    scrollIndex = ((u32)*workspace + 1) * 0x40;
    scrollXPtr = cameraState + 0x1278;
    scrollX = *(u32 *)(scrollXPtr + scrollIndex);
    *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0x08) - ((scrollX + 0x8000) & 0xFFFF0000);
    scrollIndex = ((u32)*workspace + 1) * 0x40;
    cameraState += 0x127C;
    scrollY = *(u32 *)(cameraState + scrollIndex);
    *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0x0C) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
}
