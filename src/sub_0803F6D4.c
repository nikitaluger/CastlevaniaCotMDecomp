extern s32 sub_08014990(u8 *p);
extern void _call_via_r1(void *obj, s32 f);

void sub_0803F6D4(u8 *o)
{
    u8 *a;
    u8 *s;

    a = *(u8 **)(o + 0x38);
    s = *(u8 **)(o + 0x3C);
    if (sub_08014990(a) > 0) {
        *(u32 *)(s + 0x10) = 0xFFFF0000;
    } else {
        *(u32 *)(s + 0x10) = 128 << 9;
    }
    if (*(u8 *)(o + 0x19 + (*(s16 *)(o + 0x22) << 1)) > 20) {
        _call_via_r1(o, *(s32 *)(o + 0x24));
    }
}
