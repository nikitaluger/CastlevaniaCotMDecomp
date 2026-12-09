extern void sub_080113A8(void *a, void *p);
extern void sub_08011368(void *a, void *p, s32 n, s32 m);
extern void sub_08014588(s32 v, s32 w);
extern void startScriptStep(void *a, void *b, s32 c);

void sub_0803CE00(u8 *o)
{
    u8 *a;
    u8 *b;
    u8 *p;
    s32 bits;

    do {
    a = *(u8 **)(o + 0x38);
    b = *(u8 **)(o + 0x3C);
    p = b + 0x34;
    } while (0);
    sub_080113A8(a, p);
    if ((*(u8 *)p & 2) == 0) {
        return;
    }
    bits = *(u16 *)(a + 2);
    if ((((u16) bits) & 0x10) == 0) {
        *(u32 *)(b + 0x10) = 0xFFFEC000;
    } else {
        *(u32 *)(b + 0x10) = 160 << 9;
    }
    *(u32 *)(b + 0x14) = 0xFFFEA000;
    if ((((u16) bits) & 0x10) != 0) {
        *(u32 *)(b + 8) += 128 << 12;
    } else {
        *(u32 *)(b + 8) += 0xFFF00000;
    }
    *(u32 *)(b + 0x0C) += 0x080CF3BC;
    sub_08011368(a, p, 14, 1);
    sub_08014588(*(s32 *)(b + 0x28), 0x080CF3BC);
    *(u8 *)(o + 0x19 + (*(s16 *)(o + 0x22) << 1)) = 0;
    startScriptStep(o + 0x18, o + 0x22, *(s32 *)0x08671BB0);
}
