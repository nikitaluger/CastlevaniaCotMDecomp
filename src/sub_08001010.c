extern u32 D_02021E90[];

u32 sub_08001010(u32 a0)
{
    u32 *base = D_02021E90;
    u32 *slot = (u32 *)((u8 *)base + 0x124);
    u32 old = *slot;
    *base = *base | 0x80000000;
    *slot = a0;
    return old;
}
