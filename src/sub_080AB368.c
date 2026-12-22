extern s32 sub_08005910(s32, s32);
extern void sub_0801468C(s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E0(void *, void *);

void sub_080AB368(u8 *self)
{
    s32 val38;
    u8 *r4;
    u8 *r7;
    u8 *base;
    s32 limit;
    s32 b;
    s32 c;
    s32 cx;
    s32 adj;
    s32 res;
    s32 zero;
    s32 idx;
    u8 *base18;

    val38 = *(s32 *)(self + 0x38);
    r4 = *(u8 **)(self + 0x3C);
    r7 = r4 + 0x48;
    base = (u8 *)0x02025FF0;
    cx = *(volatile s32 *)(base + 0x1750);
    if (((s32)self & ~(s32)self)) { b = 1; }
    limit = (0xE0 << 0xE) + (val38 & ~val38);
    cx = (s32)base + 0x174C;
    b = *(s32 *)cx;
    c = *(s32 *)(r4 + 8);
    if (b > c) {
        adj = b + (0x80 << 0xE);
    } else {
        adj = b + (s32)0xFFE00000;
    }
    res = c;
    if (res <= 0x007FFFFF) {
        adj = 0xA0 << 0x10;
    }
    if (res > (0xC0 << 0x11)) {
        adj = 0xB0 << 0x11;
    }
    res = sub_08005910(limit - *(s32 *)(r4 + 0x0C), adj - c);
    adj = res;
    *(s32 *)(r7 + 0x14) = adj;
    *(s32 *)(r7 + 0x18) = 0;
    sub_0801468C(val38);
    zero = 0;
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    *(u8 *)(self + 0x19 + idx) = zero;
    {
        s32 *tblp = (s32 *)0x08671BB0;
        base18 = self + 0x18;
        sub_080C31E4(base18, self + 0x22, *tblp);
    }
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    *(u8 *)(self + 0x19 + idx) = *(u8 *)(self + 0x19 + idx) + 1;
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    {
        u8 b2 = *(base18 + idx);
        void **vtbl = *(void ***)(self + 0x14);
        sub_080C31E0(self, vtbl[b2]);
    }
}
