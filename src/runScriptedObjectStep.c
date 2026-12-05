extern void stepAnimationTrack(void *, void *);
extern s32 isOutsideCameraBounds(s32, s32);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gScriptedObjectStepTable[];

struct S2A { u8 flag; };

/* Run one script step: update the entity's proximity flag, dispatch the step's
 * handler, then apply the camera-relative position correction. */
/* Run one scripted-object step: tick the current step's timer, dispatch its opcode handler from the step table, set the sprite hide flag from the camera-bounds test, then apply camera-relative scrolling unless the skip flag is set. */ void runScriptedObjectStep(u8 *entity) {
    u8 *sprite;
    u8 *work;
    u8 *animTrack;
    u8 *stepPtr;
    s32 outsideCamera;
    u8 *scriptStream;
    u32 scrollRow;
    u8 *cameraBase;
    u8 *frameCounterPtr;
    u8 *scrollXBase;
    u32 scrollX;
    u32 scrollY;
    u32 stepOpcode;
    s32 stepOffset;

    sprite = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    animTrack = work + 0x1C;
    outsideCamera = isOutsideCameraBounds(*(s32 *)(work + 0xC), *(s32 *)(work + 0x10));
    if (outsideCamera == 1) {
        ((struct S2A *)(sprite + 0x2A))->flag &= 0xBF;
    } else {
        ((struct S2A *)(sprite + 0x2A))->flag |= 0x40;
    }
    *(u32 *)(entity + 0x14) = (u32)gScriptedObjectStepTable;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    stepPtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *(u8 *)(stepPtr + 0x19) = *(u8 *)(stepPtr + 0x19) + 1;
    stepOffset = *(s16 *)(entity + 0x22) * 2;
    scriptStream = entity;
    scriptStream += 0x18;
    stepOpcode = *(u8 *)((u32)scriptStream + (u32)stepOffset);
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + stepOpcode * 4));
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;

    if ((*(u16 *)(entity + 2) & 0x8000) == 0) {
        if (*(s16 *)(work + 0x16) == 1) {
            stepAnimationTrack(sprite, animTrack);
        }
        cameraBase = gCameraState;
        frameCounterPtr = gMainWorkspace;
        frameCounterPtr += 0x18A8;
        scrollRow = ((u32)*frameCounterPtr + 1) * 0x40;
        scrollXBase = cameraBase + 0x1278;
        scrollX = *(u32 *)(scrollXBase + scrollRow);
        *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0xC) - ((scrollX + 0x8000) & 0xFFFF0000);
        scrollRow = ((u32)*frameCounterPtr + 1) * 0x40;
        cameraBase += 0x127C;
        scrollY = *(u32 *)(cameraBase + scrollRow);
        *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0x10) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
    }
}
