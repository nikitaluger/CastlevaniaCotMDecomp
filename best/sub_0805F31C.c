extern void sub_080008A0(void *dst, u32 value, u32 len);
extern s32 isGameStatusFlagSet(u32 flag);

void sub_0805F31C(u8 *arg, u32 len) {
    u8 buf[0x90];
    u32 *base;
    s32 flag;
    u32 a, b, c, d, e, f, g;

    base = *(u32 **)(arg + 0x3c);
    sub_080008A0(buf, 0x80, len);
    flag = 0;
    if (*(u16 *)(*base + 0x14) != 0) {
        flag = (u32)isGameStatusFlagSet(0) >> 31;
    }
    a = (u32)(arg + 0x18);
    b = (u32)(arg + 0x22);
    c = 0x06017C80;
    d = 0x06017C00;
    e = (u32)flag << 3;
    f = (u32)flag << 1;
    g = (u32)flag << 11;
    *(u32 *)(buf + 0x80) = a;
    *(u32 *)(buf + 0x84) = b;
    *(u32 *)(buf + 0x88) = c;
    *(u32 *)(buf + 0x8c) = d;
    {
        u32 tmp = *(u32 *)((u8 *)(*base) + 4 + e);
        s16 v = *(s16 *)((u8 *)(*base) + 4 + e);
        if (v < 0) *(u16 *)(0x020279F0 + f) = 0xFFFF;
        else *(u16 *)(0x020226EC + f) = tmp;
    }
    (void)g;
}
