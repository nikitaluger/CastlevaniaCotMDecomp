extern u8 sub_08005820(s32);
extern s32 sub_08014938(s32);
extern void sub_08011344(u8 *, u8 *, s16, s32);
extern void sub_080C31E8(u8 *, u8 *, s32, s32);

void sub_0803A344(u8 *arg0) {
    u8 *a38;
    u8 *p3C;
    u8 *anim;
    u8 *p48;
    u8 timer;
    u8 dec;
    u16 attrs;
    u16 oldAttrs;

    a38 = *(u8 **)(arg0 + 0x38);
    p3C = *(u8 **)(arg0 + 0x3C);
    anim = p3C + 0x34;
    p48 = p3C + 0x48;
    if (*(s16 *)(a38 + 0x20) == 0) {
        *(u8 *)(*(u8 **)(arg0 + 0x30) + 0x80) = 1;
    }
    if (((u32)*(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) > 9U) &&
        (*(u32 *)(*(u8 **)(arg0 + 0x30) + 0x2C) == 0)) {
        timer = sub_08005820(3);
        *(u8 *)(p48 + 0xC) = timer;
        dec = *(u8 *)(p48 + 0xD) - 1;
        *(volatile u8 *)(p48 + 0xD) = dec;
        if (dec == 0) {
            *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = 0;
            sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0, *(s32 *)0x08671BD0);
            return;
        }
        if (sub_08014938(*(s32 *)(p3C + 8)) == 1) {
            oldAttrs = *(u16 *)(a38 + 2);
            attrs = 0x10 | oldAttrs;
        } else {
            oldAttrs = *(u16 *)(a38 + 2);
            attrs = 0xFFEF & oldAttrs;
        }
        *(u16 *)(a38 + 2) = attrs;
        sub_08011344(a38, anim, *(s16 *)(0x080CF1D2 + *(u8 *)(p48 + 0xC) * 2), 0);
        *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 2, *(s32 *)0x08671BD0);
    }
}
