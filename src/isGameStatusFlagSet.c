
extern u8 gGameStatus[];
u32 isGameStatusFlagSet(u16 arg0)
{
    u8 *base;
    u32 idx;
    u32 bit;
    u32 mask;

    base = gGameStatus;
    idx = arg0 >> 5;
    bit = arg0 & 0x1F;
    mask = 1 << bit;
    idx <<= 2;
    base += 0x0C;
    return *(u32 *)(base + idx) & mask;
}
