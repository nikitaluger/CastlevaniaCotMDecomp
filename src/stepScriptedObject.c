extern void stepAnimationTrack(void *, void *);
extern s32 isOutsideCameraBounds(s32, s32);
extern s32 _call_via_r1(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gScriptedStepTable[];

/* Run one script step of a scripted entity: show or hide its sprite based on
 * camera distance, tick the current step's timer, dispatch the step's handler
 * from the entity's jump table, then convert world coordinates to
 * camera-relative screen coordinates. */
void stepScriptedObject(u8 *entity) {
    u8 *sprite;
    u8 *work;
    u8 *track;
    s32 nearby;
    u8 *stepPtr;
    u8 *camState;
    u8 *frameCounter;
    u32 scrollIdx;
    u8 *scrollXBase;
    u32 scrollX;
    u32 scrollY;
    u32 opcode;
    u8 *stepStream;
    s32 stepTemp;

    sprite = *(u8 **)(entity + 0x38);
    work = *(u8 **)(entity + 0x3C);
    track = work + 0x1C;
    nearby = isOutsideCameraBounds(*(s32 *)(work + 0xC), *(s32 *)(work + 0x10));
    if (nearby == 1) {
        ((struct AttackSpriteFlags *)(sprite + 0x2A))->flag &= 0xBF;
    } else {
        ((struct AttackSpriteFlags *)(sprite + 0x2A))->flag |= 0x40;
    }
    *(u32 *)(entity + 0x14) = (u32)gScriptedStepTable;
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
    stepPtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    *(u8 *)(stepPtr + 0x19) = *(u8 *)(stepPtr + 0x19) + 1;
    stepTemp = *(s16 *)(entity + 0x22) * 2;
    stepStream = entity;
    stepStream += 0x18;
    opcode = *(u8 *)((u32)stepStream + (u32)stepTemp);
    _call_via_r1((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + opcode * 4));
    *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;

    if ((*(u16 *)(entity + 2) & 0x8000) == 0) {
        if (*(s16 *)(work + 0x16) == 1) {
            stepAnimationTrack(sprite, track);
        }
        camState = gCameraState;
        frameCounter = gMainWorkspace;
        frameCounter += 0x18A8;
        scrollIdx = ((u32)*frameCounter + 1) * 0x40;
        scrollXBase = camState + 0x1278;
        scrollX = *(u32 *)(scrollXBase + scrollIdx);
        *(u32 *)(sprite + 0x14) = *(u32 *)(work + 0xC) - ((scrollX + 0x8000) & 0xFFFF0000);
        scrollIdx = ((u32)*frameCounter + 1) * 0x40;
        camState += 0x127C;
        scrollY = *(u32 *)(camState + scrollIdx);
        *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0x10) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
    }
}
