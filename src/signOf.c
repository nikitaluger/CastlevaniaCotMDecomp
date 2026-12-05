
extern u8 gMainWorkspace[];

s32 signOf(s32 arg0)
{
    u8 *base = gMainWorkspace;
    u32 off = 0x174C;
    s32 v = *(s32 *)(base + off) - arg0;
    if (v > 0) {
        return 1;
    }
    if (v < 0) {
        return -1;
    }
    return 0;
}
