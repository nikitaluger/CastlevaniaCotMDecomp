
extern u8 gMainWorkspace[];

s32 absYFromFocus(s32 arg0)
{
    u8 *base = gMainWorkspace;
    u32 off = 0x1750;
    s32 d = *(s32 *)(base + off) - arg0;
    if (d < 0)
        d = -d;
    return d;
}
