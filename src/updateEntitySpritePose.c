extern void uploadPendingSpriteGraphic(void *, void *);
extern s32 updateMotionState(void *, void *, void *);
extern void sub_080C31E0(void *, void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gEntityPoseScriptTable[];

/* Update the entity's sprite pose from its motion state: set graphic flags,
 * take the disabled path or advance the script when idle, then apply
 * table-driven coordinate offsets. */
/* Updates the entity sprite pose, dispatches the pose script when idle, and converts world position to screen coordinates. */ void updateEntitySpritePose(u8 *entity)
{
    u32 scrollX;
    u32 scrollY;
    u8 *sprite;
    u8 *work;
    unsigned int scrollIndex;
    u8 *posePtr;

    sprite = *((u8 **)(entity + 0x38));
    work = *((u8 **)(entity + 0x3C));

    *((u16 *)sprite) = (*((u16 *)sprite) & 0xFFF) | (((*((u16 *)(work + 0x22))) + 8) << 12);

    if (*((u8 *)(entity + 0x80)) == 0)
    {
        struct Z { u32 w; u8 b; } z = {0, 0};
        u8 *attrPtr = *((u8 **)(work + 0x28));
        *((u8 *)(attrPtr + 1)) = z.b;
        *((u8 *)(sprite + 0x2A)) &= 0xBF;
        return;
    }

    uploadPendingSpriteGraphic((void *)*((u32 *)(entity + 0x28)), (void *)*((u32 *)(work + 0x28)));

    posePtr = entity + 0x22;
    if (updateMotionState((void *)*((u32 *)(entity + 0x28)), sprite, work) == 0)
    {
        s16 poseStep;
        s32 poseOffset;
        u8 *poseBytes;

        *((u32 *)(entity + 0x14)) = (u32)gEntityPoseScriptTable;
        *((u16 *)(entity + 0x22)) = (*((u16 *)posePtr)) + 1;
        poseStep = *((s16 *)posePtr);
        *((u8 *)((entity + (poseStep * 2)) + 0x19)) += 1;
        poseStep = *((s16 *)posePtr);
        poseOffset = poseStep * 2;
        poseBytes = entity + 0x18;
        sub_080C31E0(entity, *((void **)((*((u32 *)(entity + 0x14))) + ((2 * (*((u8 *)(poseBytes + poseOffset)))) * 2))));
        *((u16 *)posePtr) = (*((u16 *)posePtr)) - 1;
    }

    {
        u8 *camera = gCameraState;
        u8 *workspace = gMainWorkspace;
        u8 *cameraScroll;
        u32 scrollIdx;
        u32 scrollVal;

        workspace += 0x18A8;
        scrollIdx = (((u32)(*workspace)) + 1) << 6;
        cameraScroll = camera + 0x1278;
        scrollVal = *((u32 *)(cameraScroll + scrollIdx));
        scrollX = scrollVal;
        *((u32 *)(sprite + 0x14)) = (*((u32 *)(work + 0x08))) - ((scrollX + 0x8000) & 0xFFFF0000);

        scrollIndex = (1 + ((u32)(*workspace))) << 6;
        scrollIdx = scrollIndex;
        camera += 0x127C;
        scrollVal = (scrollY = *((u32 *)(camera + scrollIdx)));
        *((u32 *)(sprite + 0x18)) = (*((u32 *)(work + 0x0C))) - ((scrollVal + 0xFFFF8000) & 0xFFFF0000);
    }
}
