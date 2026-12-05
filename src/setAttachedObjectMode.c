void setAttachedObjectMode(void *arg0, s32 arg1, void *arg2)
{
    *(s32 *)((u8 *)arg0 + 0x5C) = arg1;
    if (arg1 != 0) {
        *(u8 *)(*(u32 *)((u8 *)arg2 + 0x28) + 1) = 5;
    } else {
        *(u8 *)(*(u32 *)((u8 *)arg2 + 0x28) + 1) = arg1;
    }
}
