extern void stepAnimationTrack(void *, void *);
extern s32 isOutsideCameraBounds(s32, s32);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gScriptStepTable[];

struct S2A { u8 flag; };

/* Run one script step: update the entity's proximity flag, dispatch the step's
 * handler, then apply the camera-relative position correction. */
/* Run one scripted-entity step: show or hide the sprite by camera bounds, advance the step timer, dispatch the step's handler, then apply the camera scroll to the sprite screen position. */ void runScriptedEntityStep(u8 *entity) {
    u8 *sprite;
    u8 *work;
    u8 *animTarget;
    u8 *stepPtr;
    s32 onScreen;
    u8 *scriptBase;
    u32 scrollIdx;
    u8 *scrollBase;
    u8 *frameCounterPtr;
    u8 *xScrollBase;
    u32 xScroll;
    u32 yScroll;
    u32 opcode;
    s32 stepOffset;

    sprite = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    animTarget = work + 0x18;
    onScreen = isOutsideCameraBounds(*(s32 *)(work + 0xC), *(s32 *)(work + 0x10));
    if (onScreen == 1) {
        ((struct S2A *)(sprite + 0x2A))->flag &= 0xBF;
    } else {
        ((struct S2A *)(sprite + 0x2A))->flag |= 0x40;
    }
    *(u32 *)(entity + 0x14) = (u32)gScriptStepTable;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    stepPtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *(u8 *)(stepPtr + 0x19) = *(u8 *)(stepPtr + 0x19) + 1;
    stepOffset = *(s16 *)(entity + 0x22) * 2;
    scriptBase = entity;
    scriptBase += 0x18;
    opcode = *(u8 *)((u32)scriptBase + (u32)stepOffset);
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + opcode * 4));
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;

    if ((*(u16 *)(entity + 2) & 0x8000) == 0) {
        if (*(s16 *)(work + 0x16) == 1) {
            stepAnimationTrack(sprite, animTarget);
        }
        scrollBase = gCameraState;
        frameCounterPtr = gMainWorkspace;
        frameCounterPtr += 0x18A8;
        scrollIdx = ((u32)*frameCounterPtr + 1) * 0x40;
        xScrollBase = scrollBase + 0x1278;
        xScroll = *(u32 *)(xScrollBase + scrollIdx);
        *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0xC) - ((xScroll + 0x8000) & 0xFFFF0000);
        scrollIdx = ((u32)*frameCounterPtr + 1) * 0x40;
        scrollBase += 0x127C;
        yScroll = *(u32 *)(scrollBase + scrollIdx);
        *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0x10) - ((yScroll + 0xFFFF8000) & 0xFFFF0000);
    }
}
