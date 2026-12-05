
void sub_08000BE8(u8 *block);
void sub_080016C4(u8 *arg0, s32 arg1)
{
    u16 mask = (u16)((0x10000 << arg1) >> 16);
    u16 flags = *(u16 *)(arg0 + 0x34);
    if (flags & mask) {
        u16 f = flags & ~mask;
        u32 zero = 0;
        void **slot;
        *(u16 *)(arg0 + 0x34) = f;
        slot = (void **)(arg0 + 0x3C + (arg1 << 4));
        sub_08000BE8(*slot);
        *slot = (void *)zero;
    }
}
