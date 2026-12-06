extern s32 sub_0805F9B4(s32, s32);
extern void sub_0800168C(void *, s32, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E4(void *, void *, s32);

void sub_08094BE4(u8 *self)
{
    u8 *src;
    u8 *me;
    u8 *child;
    void *p3C;
    s32 check;
    s32 idx;
    u16 flags;
    u32 mask;
    u8 zero;
    u8 *slot;
    u8 *base18;
    u8 b;
    void **vtbl;
    u32 *g;

    src = *(u8 **)(self + 0xAC);
    me = self;
    child = *(u8 **)(src + 4);
    check = sub_0805F9B4((s32)*(s16 *)(child + 0) << 16, (s32)*(s16 *)(child + 2) << 16);
    if (check == 1) {
        sub_080C31E0(me, *(void **)(me + 0x24));
        return;
    }
    sub_0800168C(me, 0, 8, 0);
    p3C = *(void **)(me + 0x3C);
    if (p3C == 0) {
        sub_080C31E0(me, *(void **)(me + 0x24));
        return;
    }
    *(void **)((u8 *)p3C + 4) = (void *)(0x0810086C + (*(u16 *)(*(u8 **)(src + 4) + 6) << 3));
    *(u32 *)p3C = 0;
    flags = *(u16 *)(me + 2);
    mask = 0x80 << 5;
    zero = 0;
    flags |= mask;
    *(u16 *)(me + 2) = flags;
    idx = (s16)*(s16 *)(me + 0x22) * 2;
    *(u8 *)(me + 0x19 + idx) = zero;
    g = (u32 *)0x08671BB0;
    base18 = me + 0x18;
    sub_080C31E4(base18, me + 0x22, *g);
    idx = (s16)*(s16 *)(me + 0x22) * 2;
    *(u8 *)(me + 0x19 + idx) = *(u8 *)(me + 0x19 + idx) + 1;
    idx = (s16)*(s16 *)(me + 0x22) * 2;
    slot = base18 + idx;
    b = *slot;
    vtbl = *(void ***)(me + 0x14);
    sub_080C31E0(me, vtbl[b]);
}
