extern void sub_08003A6C(void *, s32, void *);
extern void sub_0808BBAC(s32, s32, s32);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E0(void *, void *);

void sub_08081FC0(u8 *self)
{
    u8 *p4;
    u8 *r6;
    u32 zero;
    u16 v1000;
    s32 idx;
    u8 *base18;

    p4 = *(u8 **)(self + 0x6C) + 4;
    r6 = *(u8 **)(self + 0x38);
    *(u32 *)(p4 + 0x2C) = 0;
    *(u32 *)(p4 + 0x30) = 0;
    *(u32 *)(p4 + 0x34) = 0;
    *(u32 *)(p4 + 0x38) = 0;
    *(u32 *)(p4 + 0x3C) = 0;
    *(void **)(p4 + 0x18) = *(void **)(self + 0x24);
    *(void **)(self + 0x24) = (void *)0x0808449D;
    zero = 0;
    v1000 = 0x1000;
    *(u16 *)(r6 + 4) = v1000;
    *(u16 *)(r6 + 6) = v1000;
    *(void **)(r6 + 0x24) = (void *)0x084F52C8;
    sub_08003A6C(p4 + 0x1C, 0, (void *)0x084F52F0);
    *(u32 *)(r6 + 0x14) = 0xF0 << 0x0F;
    *(u32 *)(r6 + 0x18) = 0xA0 << 0x0F;
    *(u32 *)(p4 + 0x10) = 0x80 << 1;
    *(u16 *)(0xA0 << 0x13) = 0x4010;
    sub_0808BBAC(0x40, 1, 3);
    *(u32 *)(p4 + 0x14) = 1;
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    *(u8 *)(self + 0x19 + idx) = zero;
    base18 = self + 0x18;
    sub_080C31E4(base18, self + 0x22, *(s32 *)0x08671BB0);
    idx = (s16)*(s16 *)(self + 0x22) * 2;
    *(u8 *)(self + 0x19 + idx) = *(u8 *)(self + 0x19 + idx) + 1;
    base18 = base18 + idx;
    {
        u8 b = *base18;
        void **vtbl = *(void ***)(self + 0x14);
        sub_080C31E0(self, vtbl[b]);
    }
}
