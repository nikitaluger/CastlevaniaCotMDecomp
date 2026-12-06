extern u8 gCameraState[];

s32 sub_080602C0(void)
{
    u8 *state = gCameraState;

    if (state[0x145C] & 8) {
        *(u32 *)(state + 0x1448) = *(u32 *)(state + 0x144C) + 0x2E0;
    } else {
        *(u32 *)(state + 0x1448) = *(u32 *)(state + 0x144C) + 0x2A0;
    }
    *(u32 *)(state + 0x144C) = *(u32 *)(state + 0x1448);
    state[0x1443] = 0;
    (*(u32 *)(state + 0x1454))++;
    return 0;
}
