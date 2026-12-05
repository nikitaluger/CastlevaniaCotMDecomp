s32 applyFacingSign(void *arg0, s32 arg1)
{
    if (*(u16 *)((u8 *)arg0 + 2) & 0x10) {
        return -arg1;
    }
    return arg1;
}
