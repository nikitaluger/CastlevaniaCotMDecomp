extern s32 sub_0800583C(s32);
extern s32 sub_08005820(s32);
extern void sub_0808E348(s32, s32, s32, s32, s32, s32, s32);
extern void sub_080C31E4(void *, void *, s32);

void sub_080A1654(u8 *self)
{
    u8 *t5;
    s32 *o3c;
    s32 idx;
    u8 *slot;
    u8 *o2a;
    u8 *q18;
    u8 *q22;
    s32 i;
    s32 v;
    s32 r;
    s32 zero;

    t5 = *(u8 **)(self + 0x38);
    o3c = *(s32 **)(self + 0x3C);
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    slot = self + 0x19 + idx;
    if ((*slot & 2) == 0) {
        *(u16 *)t5 = (*(u16 *)t5 & 0x0FFF) | (0xE0 << 8);
    }
    i = 0;
    o2a = t5 + 0x2A;
    q18 = self + 0x18;
    q22 = self + 0x22;
    do {
        v = sub_0800583C(0xC0 << 9);
        r = -sub_08005820(0xA0 << 0x0B);
        sub_0808E348(o3c[2], o3c[3] + (s32)0xFFE00000, r, v, 0x16C1, i & 1, 8);
        i++;
    } while (i <= 0x1F);
    *o2a &= 0xBF;
    zero = 0;
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    slot = self + 0x19 + idx;
    *slot = zero;
    sub_080C31E4(q18, q22, *(s32 *)0x08671BB0);
}
