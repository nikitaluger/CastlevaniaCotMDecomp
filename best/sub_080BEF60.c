struct S_02021E90_b {
    u8 _0x000[0x125C];
    u32 v;
    u8 _pad0[0x1361 - 0x1260];
    u8 f1361;
    u8 _pad1[2];
    u8 b1364;
    u8 b1365;
    u8 b1366;
    u8 b1367;
};
extern struct S_02021E90_b gCameraState;

void sub_080BEF60(void) {
    gCameraState.f1361 = 7;
    gCameraState.b1366 = gCameraState.b1364;
    gCameraState.b1367 = gCameraState.b1365;
    if (gCameraState.b1364 == 0)
        *(vu8 *)0x04000005 = 0xE2;
    else
        *(vu8 *)0x04000005 = gCameraState.b1364 - 1;
}
