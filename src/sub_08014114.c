extern u8 gCameraState[];
extern u8 gMainWorkspace[];

s32 sub_08014114(s32 arg0, s32 arg1, u16 arg2, s32 arg3, u16 arg4, u16 arg5) {
    s32 x = arg0;
    s32 y = arg1;
    u8 *cam = gCameraState;
    u8 *g = gMainWorkspace;
    u32 off = ((*(u8 *)(g + 0x18A8) + 1) << 6);
    u8 *camXPtr = cam + 0x1278;
    s32 camX = *(s32 *)(camXPtr + off);
    s32 camX2 = camX + 0xF00000;
    s32 camY = *(s32 *)((u8 *)gCameraState + 0x127C + off);
    s32 camY2 = camY + 0xA00000;
    if (x + (arg3 << 16) < camX) goto fail;
    if (x + (arg2 << 16) > camX2) goto fail;
    if (y + (arg5 << 16) < camY) goto fail;
    if (y + (arg4 << 16) <= camY2) goto succ;
fail:
    return 0;
succ:
    return 1;
}
