s32 sub_08014812(s32 arg0)
{
    s32 v1 = arg0 & 0xFFFF;
    if (v1 == 0 || v1 == 0x8000) return 0;
    if ((u32)(v1 - 1) <= 0x7FFE) return 1;
    return -1;
}
