extern u8 gCameraState[];
extern u8 gMainWorkspace[];

s32 sub_08014114(s32 arg0, s32 arg1, u16 arg2, s32 arg3, u16 arg4, u16 arg5) {
    s32 x = arg0;
    s32 y = arg1;
    u8 *cam = gCameraState;
    u8 *g = gMainWorkspace;
    u32 off = ((*(u8 *)(g + 0x18A8) + 1) << 6);
    s32 camX = *(s32 *)(cam + 0x1278 + off);
    s32 camY = *(s32 *)((u8 *)gCameraState + 0x127C + off);
    if (x + (arg3 << 16) < camX) return 0;
    if (x + (arg2 << 16) > camX + 0xF00000) return 0;
    if (y + (arg5 << 16) < camY) return 0;
    if (y + (arg4 << 16) > camY + 0xA00000) return 0;
    return 1;
}
