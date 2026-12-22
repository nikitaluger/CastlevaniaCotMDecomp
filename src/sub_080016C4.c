void freeHeapBlock(u8 *block);
void sub_080016C4(u8 *arg0, s32 arg1)
{
    u8 *slot;
    u32 flags;
    u16 mask;
    slot = arg0;
    mask = (u16)((0x10000 << arg1) >> 16);
    flags = *(u16 *)(slot + 0x34);
    if (mask & flags) {
        u16 f = flags & ~mask;
        u32 zero = 0;
        s32 off;
        *(u16 *)(slot + 0x34) = f;
        off = arg1 << 4;
        slot = (u8 *)slot + 0x3C;
        slot = (u8 *)slot + off;
        freeHeapBlock(*(void **)slot);
        *(void **)slot = (void *)zero;
    }
}
