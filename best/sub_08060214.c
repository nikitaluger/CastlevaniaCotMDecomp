extern u8 D_02021E90[];
extern u8 D_02025358[];
extern u8 D_02025FF0[];

s32 sub_08060214(void)
{
    u8 *g58;
    u8 *base;
    u8 *b;
    u8 *p;
    u8 flags;
    u32 one;
    u8 v;
    u16 status;
    u8 flags2;

    g58 = D_02025358;
    base = D_02021E90;
    p = base + 0x145C;
    flags = *p;
    one = 1;
    b = base;
    if ((flags & one) == 0) {
        *p = flags | 1;
        return 2;
    }
    v = g58[0x0C];
    if ((v & 0x80) != 0 || v == 0) {
        if ((*(u16 *)(b + 0x146C) & one) == 0) {
            return 2;
        }
    } else {
        status = *(u16 *)(D_02025FF0 + 0x28);
        if ((status & one) == 0) {
            return 2;
        }
    }
    p = base + 0x145C;
    flags2 = *p;
    if ((flags2 & 2) != 0) {
        *p = flags2 & 0xFD;
        *(base + 0x143C) = *(base + 0x1444);
    }
    *p = *p & 0xFE;
    *(u32 *)(base + 0x1454) = *(u32 *)(base + 0x1454) + 1;
    return 0;
}
