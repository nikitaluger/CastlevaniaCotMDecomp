extern s32 isOutsideCameraBounds(s32, s32);
extern s32 sub_080C31E0(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gScriptedAttackStepTable[];

struct TargetFlags { u8 flag; };

/* Entity reaction: handles a check result by setting a movement byte and a target
 * flag, dispatches a message from the entity's per-state table, then aligns the
 * target to the current room's coordinate table. */
/* One step of a scripted targeted attack: outside the camera it clears the target hit state and shows its sprite; inside it marks the target hit, hides the sprite, advances the step stream, dispatches the current step handler via sub_080C31E0, and (unless the skip-anim flag is set) repositions the sprite relative to the camera scroll. */ void updateScriptedTargetedAttack(u8 *entity) {
    u8 *sprite;
    u8 *work;
    u8 *workTail;
    s32 outsideCamera;
    u8 *stepRef;
    u8 *camera;
    u8 *scrollXPtr;
    u8 *frameCounter;
    u32 scrollRow;
    u32 scrollX;
    u32 scrollY;
    u32 stepOpcode;
    u8 *stepStream;
    s32 stepOffset;

    sprite = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    workTail = work + 0x34;
    outsideCamera = isOutsideCameraBounds(*(s32 *)(work + 0x8), *(s32 *)(work + 0xC));
    if (outsideCamera == 1) {
        *(u8 *)(*(u8 **)(workTail + 4) + 1) = 0;
        ((struct TargetFlags *)(sprite + 0x2A))->flag &= 0xBF;
    } else {
        *(u8 *)(*(u8 **)(workTail + 4) + 1) = 7;
        ((struct TargetFlags *)(sprite + 0x2A))->flag |= 0x40;
    }
    *(u32 *)(entity + 0x14) = (u32)gScriptedAttackStepTable;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    stepRef = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *(u8 *)(stepRef + 0x19) = *(u8 *)(stepRef + 0x19) + 1;
    stepOffset = *(s16 *)(entity + 0x22) * 2;
    stepStream = entity;
    stepStream += 0x18;
    stepOpcode = *(u8 *)((u32)stepStream + (u32)stepOffset);
    sub_080C31E0((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + stepOpcode * 4));
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;

    if ((*(u16 *)(entity + 2) & 0x8000) == 0) {
        camera = gCameraState;
        frameCounter = gMainWorkspace;
        frameCounter += 0x18A8;
        scrollRow = ((u32)*frameCounter + 1) * 0x40;
        scrollXPtr = camera + 0x1278;
        scrollX = *(u32 *)(scrollXPtr + scrollRow);
        *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0x8) - ((scrollX + 0x8000) & 0xFFFF0000);
        scrollRow = ((u32)*frameCounter + 1) * 0x40;
        camera += 0x127C;
        scrollY = *(u32 *)(camera + scrollRow);
        *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0xC) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
    }
}
