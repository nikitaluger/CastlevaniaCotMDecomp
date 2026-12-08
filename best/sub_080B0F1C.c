extern s32 sub_080B1960(void *b, void *c);
extern s32 sub_080B318C(void *o);
extern void sub_080B317C(void *o);
extern void sub_080B2FFC(void *o);

void sub_080B0F1C(u8 *o)
{
    u8 *b;
    u8 *c;
    u8 *p;
    s32 v;

    b = *(u8 **)(o + 0x3C);
    p = b + 0x48;
    c = *(u8 **)(o + 0x4C);
    sub_080B1960(b, c);
    if ((u32)(*(u32 *)(b + 8) + 0xFF5FFFFF) > 0x00BFFFFE) {
        goto l1;
    }
    if (sub_080B318C(o) != 0) {
        sub_080B317C(o);
    }
l1:
    *(u8 *)(p + 5) += 1;
    if ((s8)*(u8 *)(p + 5) == 100) {
        *(u8 *)(p + 5) = 0;
        sub_080B2FFC(o);
    }
    v = *(s8 *)(c + 0x35); *(u32 *)(b + 0x10) = v << 15;
    v = *(s32 *)(b + 0x0C);
    if (v > (188 << 17)) {
        *(u32 *)(b + 0x14) = 0xFFFFC000;
    } else if (v > 0x016FFFFF) {
        *(u32 *)(b + 0x14) = 0;
    } else {
        *(u32 *)(b + 0x14) = 128 << 7;
    }
}
