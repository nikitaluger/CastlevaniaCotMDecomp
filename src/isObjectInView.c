extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/**
 * Tests whether an object at (posX, posY) in 16.16 fixed point, expanded by the left/right/top/bottom
 * offsets, overlaps the visible camera rectangle (240x160). Returns 1 when the object is in view and 0
 * when it is fully off screen.
 */
s32 isObjectInView(s32 posX, s32 posY, u16 left, s32 right, u16 top, u16 bottom) {
    s32 objX = posX;
    s32 objY = posY;
    u8 *camera = gCameraState;
    u8 *mainWorkspace = gMainWorkspace;
    u32 slotOffset = ((*(u8 *)(mainWorkspace + 0x18A8) + 1) << 6);
    u8 *viewLeftPtr = camera + 0x1278;
    s32 viewLeft = *(s32 *)(viewLeftPtr + slotOffset);
    s32 viewRight = viewLeft + 0xF00000;
    s32 viewTop = *(s32 *)((u8 *)gCameraState + 0x127C + slotOffset);
    s32 viewBottom = viewTop + 0xA00000;
    if (objX + (right << 16) < viewLeft) goto fail;
    if (objX + (left << 16) > viewRight) goto fail;
    if (objY + (bottom << 16) < viewTop) goto fail;
    if (objY + (top << 16) <= viewBottom) goto succ;
fail:
    return 0;
succ:
    return 1;
}
