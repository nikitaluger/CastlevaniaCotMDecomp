extern u8 gMainWorkspace[];

s32 sub_08014964(s32 arg0)
{
    u32 k = 0x1750;
    s32 v = *(s32 *)(gMainWorkspace + k) - arg0;
    if (v > 0) return 1;
    if (v < 0) return -1;
    return 0;
}
