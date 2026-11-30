void stepAnimationTrack(void *, void *);
void advanceMotion(void *, s32);
s32 updateObjectDisplayState(void *, void *);
s32 isOutsideCameraBounds(s32, s32);
void sub_080C31E0(void *, void *);

extern u8 D_0866DBB4[];
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

struct Target { u8 unk0; u8 hitFlags; };

/* Entity script update: mark the linked target's hit flag, run one script
 * command, then write the camera-relative position back to the parent. */
void updateParentBoundScriptSprite(u8 *self) {
    u8 *parent;
    u8 *workState;
    u8 *animState;
    struct Target *target;
    u32 camX;
    u32 camY;
    u32 cameraIdx;

    parent = *(u8 **)(self + 0x38);
    workState = *(u8 **)(self + 0x3C);
    animState = workState + 0x34;
    target = *(struct Target **)(workState + 0x28);
    target->hitFlags |= 1;

    if (isOutsideCameraBounds(*(s32 *)(workState + 8), *(s32 *)(workState + 0xC)) == 1) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    if (updateObjectDisplayState(parent, workState) == 0) {
        *(u32 *)(self + 0x14) = (u32)D_0866DBB4;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        {
            u8 *stepEntry = (u8 *)((s32)*(s16 *)(self + 0x22) * 2 + (s32)self);
            *(u8 *)(stepEntry + 0x19) = *(u8 *)(stepEntry + 0x19) + 1;
        }
        {
            s32 idx = *(s16 *)(self + 0x22) * 2;
            u8 *scriptBase = self + 0x18;
            u32 stepId = *(u8 *)(scriptBase + idx);
            sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + stepId * 4));
        }
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;

        if ((*(u16 *)(self + 2) & 0x8000) == 0) {
            stepAnimationTrack(parent, animState);
            advanceMotion(workState, 0);
        } else {
            return;
        }
    }

    *(u16 *)(*(u8 **)(workState + 0x28) + 0x14) = 0;
    {
        u8 *cameraTable = gCameraState;
        u8 *roomIndex = gMainWorkspace;
        u8 *cameraXPtr;
        u32 idx;
        u32 cameraValue;
        roomIndex += 0x18A8;
        idx = (((u32) (*roomIndex)) + 1) << 6;
        cameraXPtr = cameraTable + 0x1278;
        cameraValue = *((u32 *) (cameraXPtr + idx));
        camX = cameraValue;
        *((u32 *) (parent + 0x14)) = (*((u32 *) (workState + 0x08))) - ((camX + 0x8000) & 0xFFFF0000);
        cameraIdx = (1 + ((u32) (*roomIndex))) << 6;
        idx = cameraIdx;
        cameraTable += 0x127C;
        cameraValue = (camY = *((u32 *) (cameraTable + idx)));
        *((u32 *) (parent + 0x18)) = (*((u32 *) (workState + 0x0C))) - ((cameraValue + 0xFFFF8000) & 0xFFFF0000);
    }
}
