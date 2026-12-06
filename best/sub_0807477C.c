extern s32 sub_0806D518(void *, void *);
extern void sub_08003740(void *);
extern void sub_080C31E4(void *, void *, s32);
extern s32 sub_080C364C(s32, s32);
extern void sub_0806D588(void *, void *);
extern void sub_080C31E0(void *, void *);
extern void sub_0806D2F8(void *, void *);

void sub_0807477C(u8 *self)
{
    u8 *o;
    u8 *t;
    u8 *r7;
    u8 *base;
    s32 v;
    s32 zero;
    s32 idx;

    o = *(u8 **)(self + 0x6C);
    t = *(u8 **)(self + 0x38);
    if (sub_0806D518(self, o + 4) != 0) {
        return;
    }
    base = (u8 *)0x02025FF0;
    *(u16 *)t = *(u16 *)(base + 0x18C2);
    zero = 0;
    sub_08003740(o + 0x20);
    r7 = *(u8 **)(o + 0x04 + 0x4C);
    if (*(u8 *)(r7 + 1) == *(u8 *)(o + 0x54)) {
        v = *(s32 *)(o + 0x04 + 0x10) - 1;
        *(s32 *)(o + 0x04 + 0x10) = v;
        if (v != 0) {
            v = *(s32 *)(r7 + 0x0C) - *(s32 *)(o + 0x04);
            *(u32 *)(o + 0x04) = *(u32 *)(o + 0x04) + sub_080C364C(v, 0x14);
            v = *(s32 *)(r7 + 0x10) - *(s32 *)(o + 0x04 + 0x04);
            *(u32 *)(o + 0x04 + 0x04) = *(u32 *)(o + 0x04 + 0x04) + sub_080C364C(v, 0x14);
            sub_0806D588(t, o + 4);
            if (*(u8 *)(base + 0x173A) == 0x1C ||
                (*(u8 *)(base + 0x14ED) == 0 && *(s32 *)(base + 0x10) != 0)) {
                sub_080C31E0(self, *(void **)(self + 0x24));
            } else {
                sub_0806D2F8(self, t);
            }
            return;
        }
    }
    *(u8 *)(*(u8 **)(o + 0x04 + 0x2C) + 1) = zero;
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    *(u8 *)(self + 0x19 + idx) = zero;
    sub_080C31E4(self + 0x18, self + 0x22, *(s32 *)0x08671BB0);
}
