extern s32 hitTestEntities(void *);
extern s32 sub_080C31E0(void *, s32);
extern s32 sub_080C31E8(void *, void *, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gScriptedActorAnimStepTable[];
extern s32 gScriptEventCallbacks;

struct HitTarget { u8 pad; u8 hitState; };
struct MotionFlags { u16 bits; };

/* Advance an actor's animation step: mark a collision, dispatch the current
 * sequence entry, then place its screen position relative to the camera. */
/* Advance the actor's scripted animation: handle collision flags, dispatch the current step handler, then place the sprite relative to the camera. */ void updateScriptedActorAnimation(u8 *self) {
    u8 *sprite;
    u8 *motion;
    u8 *stepBase;
    u8 *cameraBase;
    u8 *scrollXBase;
    u8 *cameraIndex;
    u32 scrollRowOffset;
    u32 cameraScrollX;
    u32 cameraScrollY;
    u32 stepOpcode;
    s32 stepOffset;
    u8 *currentStepEntry;
    u8 *prevStepEntry;
    s32 isActive;
    s32 *eventCallbackPtr;

    sprite = *(u8 **)(self + 0x38);
    motion = *(u8 **)(self + 0x3C);
    if (hitTestEntities(*(u8 **)(motion + 0x28)) != 0) {
        ((struct MotionFlags *)motion)->bits |= 1;
    }
    isActive = *(u16 *)motion & 1;
    stepBase = self + 0x18;
    if (isActive) {
        ((struct HitTarget *)(*(u8 **)(motion + 0x28)))->hitState = 0;
        stepOffset = *(s16 *)(self + 0x22) * 2;
        prevStepEntry = (u8 *)((s32)stepOffset + (s32)self);
        if (*(u8 *)(prevStepEntry + 0x1A) != 1) {
            *(u8 *)(prevStepEntry + 0x1B) = 0;
            eventCallbackPtr = &gScriptEventCallbacks;
            sub_080C31E8(stepBase, self + 0x22, 1, *eventCallbackPtr);
        }
    }
    *(u32 *)(self + 0x14) = (u32)gScriptedActorAnimStepTable;
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
    currentStepEntry = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
    *(u8 *)(currentStepEntry + 0x19) = *(u8 *)(currentStepEntry + 0x19) + 1;
    stepOffset = *(s16 *)(self + 0x22) * 2;
    stepOpcode = *(u8 *)((u32)stepBase + (u32)stepOffset);
    sub_080C31E0(self, *(u32 *)(*(u32 *)(self + 0x14) + stepOpcode * 4));
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    if ((*(u16 *)(self + 2) & 0x8000) != 0) return;
    cameraBase = gCameraState;
    cameraIndex = gMainWorkspace;
    cameraIndex += 0x18A8;
    scrollRowOffset = ((u32)*cameraIndex + 1) * 0x40;
    scrollXBase = cameraBase + 0x1278;
    cameraScrollX = *(u32 *)(scrollXBase + scrollRowOffset);
    *(u32 *)(sprite + 0x14) = *(u32 *)(motion + 8) - ((cameraScrollX + 0x8000) & 0xFFFF0000);
    scrollRowOffset = ((u32)*cameraIndex + 1) * 0x40;
    cameraBase += 0x127C;
    cameraScrollY = *(u32 *)(cameraBase + scrollRowOffset);
    *(u32 *)(sprite + 0x18) = *(u32 *)(motion + 0xC) - ((cameraScrollY + 0xFFFF8000) & 0xFFFF0000);
}
