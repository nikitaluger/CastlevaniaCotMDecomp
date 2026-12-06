void sub_0801604C(s32 *arg0) {
    s32 x;
    s32 y;
    s32 flags;
    *(u16 *)(arg0[7]) = *(u16 *)((u8 *)arg0 + 2);
    flags = *(u16 *)((u8 *)arg0 + 2);
    if (flags & 0xF0) {
        if (flags & 0x60) {
            x = arg0[3] - (arg0[1] + arg0[5]);
            *(s32 *)(arg0[7] + 4) = x;
            y = 0;
        } else {
            *(s32 *)(arg0[7] + 4) = flags & 0x60;
            y = arg0[4] - (arg0[2] + arg0[6]);
        }
    } else {
        x = arg0[3] - (arg0[1] + arg0[5]);
        *(s32 *)(arg0[7] + 4) = x;
        y = arg0[4] - (arg0[2] + arg0[6]);
    }
    *(s32 *)(arg0[7] + 8) = y;
    *(s32 *)(arg0[7] + 0x10) = 0;
    *(s32 *)(arg0[7] + 0xC) = 0;
}
