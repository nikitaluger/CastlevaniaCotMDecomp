extern void sub_0806A7AC(void *a, u8 *work, s32 mode);
extern void sub_08005E80(u16 id);
extern void sub_0806DE0C(void);
extern void sub_080C31E8(void *a, void *b, s32 c, s32 fn);
extern u8 *sub_0806D2A0(u8 *self, s32 a, s32 b, s32 c);

s32 sub_0806B820(u8 *self, void *arg1, u8 *work, u8 *out)
{
    u8 *gs;
    u8 *ws;
    u8 *p;
    s32 st;
    s32 r;

    st = *(s32 *)(work + 0x5C);
    gs = (u8 *)0x02025368;

    if (st > 0x0A)
        return 0;
    ws = (u8 *)0x02025FF0;
    if (st != 0)
        goto done0;

    if (*(u32 *)(ws + 0x24) != 0) {
  u16 temp;
        temp = *(u16 *)(ws + 0x2A);
        if ((temp & 0x40) == 0)
            goto l93c;
    } else {
        if ((*(u16 *)((u8 *)0x02021E90 + 0x146E) & 0x40) == 0)
            goto l93c;
    }
    if (*(u32 *)(ws + 0x24) != 0) {
        if ((*(u16 *)(gs + 0x3C0) & *(u16 *)(ws + 0x28)) == 0)
            goto l93c;
    } else {
        if ((*(u16 *)(gs + 0x3C0) & *(u16 *)((u8 *)0x02021E90 + 0x146C)) == 0)
            goto l93c;
    }
    if (*(u8 *)(gs + 0x3CD) == 0)
        goto l93c;
    if (*(s32 *)(work + 0x4C) == 0)
        *(s32 *)(work + 0x4C) = 1;
    *(s32 *)(work + 0x58) = 0x28;
    *(s32 *)(work + 0x40) = 0;
    *(u32 *)(out + 0x0C) = *(u32 *)(0x080E03A0 + 0x28 + *(s32 *)(work + 0x44) * 0x58);
    sub_0806A7AC(arg1, work, 0x0D);
    sub_08005E80(0x66);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    sub_080C31E8(self + 0x18, self + 0x22, 0x16, *(s32 *)0x08671BD0);
    do {
p = sub_0806D2A0(self, 0x2D, 0x1E, 2);
    if (p != 0)
        *(s32 *)(p + 0x7C) = 2;
} while (0);
    do {
p = sub_0806D2A0(self, 0x2D, 0x1E, 2);
    if (p != 0)
        *(s32 *)(p + 0x7C) = 3;
    return 2;

l93c:
    if (*(u32 *)(ws + 0x24) != 0) {
        if ((*(u16 *)(gs + 0x3BE) & *(u16 *)(ws + 0x28)) == 0)
            return 0;
    } else {
        if ((*(u16 *)(gs + 0x3BE) & *(u16 *)((u8 *)0x02021E90 + 0x146C)) == 0)
            return 0;
    }
    r = *(s32 *)(work + 0x4C);
    do { if (r == 0) {
        *(s32 *)(work + 0x40) = 0;
        *(u32 *)(out + 0x0C) = *(u32 *)(0x080E03A0 + 0x18 + *(s32 *)(work + 0x44) * 0x58);
        *(s32 *)(work + 0x4C) = 1;
        *(s32 *)(work + 0x50) = 0;
        sub_0806A7AC(arg1, work, 0x0A);
        sub_08005E80(0x65);
        sub_0806DE0C();
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        sub_080C31E8(self + 0x18, self + 0x22, 0x03, *(s32 *)0x08671BD0);
        return 1;
    } } while (0);
    if (r != 1)
        return 0;
    if (*(u8 *)(gs + 0x3C8) == 0)
        return 0;
    *(u32 *)(out + 0x0C) = *(u32 *)(0x080E03A0 + 0x1C + *(s32 *)(work + 0x44) * 0x58);
    *(s32 *)(work + 0x4C) = 2;
    *(s32 *)(work + 0x50) = 0;
    sub_0806A7AC(arg1, work, 0x0C);
    sub_08005E80(0x65);
    sub_0806DE0C();
    return 1;

done0:
    return 0;
} while (0);
}
