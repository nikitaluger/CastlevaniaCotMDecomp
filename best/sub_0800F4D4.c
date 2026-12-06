extern s32 sub_0800EB44(s32, s32, s32);
extern void sub_080063D4(void *);
extern s32 sub_08000E98(s32, void *, void *, s32, s32);

s32 sub_0800F4D4(u32 arg0, u8 arg1, u16 arg2)
{
    u16 v;
    u32 base;
    u32 result;
    u8 idx;
    u8 *g;
    u32 p;
    s32 stackArg;

    v = arg2;
    base = v;
    g = (u8 *)0x02025368;
    if (arg0 == 0) {
        idx = arg1 - 1;
        if (*(g + 0x316 + idx) == 0) {
            return sub_0800EB44(0x812A, v, 0x80 << 1);
        }
        result = *(volatile u32 *)(0x0866CF8C + (idx << 2));
    } else {
        idx = arg1 - 1;
        if (*(g + (0xC3 << 2) + idx) == 0) {
            return sub_0800EB44(0x812A, base, 0x80 << 1);
        }
        result = *(volatile u32 *)(0x0866CF8C + 0x28 + (idx << 2));
        base = v;
    }
    base += 0x80;
    base <<= 5;
    base += 0x06008000;
    sub_080063D4((void *)base);
    p = (v << 5) + 0x06008000;
    stackArg = 0x10;
    return sub_08000E98(1, (void *)base, (void *)p, 0x80 << 1, stackArg);
}
