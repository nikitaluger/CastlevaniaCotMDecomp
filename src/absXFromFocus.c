extern u8 D_02025FF0[];

s32 absXFromFocus(s32 arg0) {
    u32 off = 0x174C;
    s32 v;
    if (off == 0) off = 0;
    v = *(s32 *)(D_02025FF0 + off) - arg0;
    if (v < 0)
        v = -v;
    return v;
}
