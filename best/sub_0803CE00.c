extern void sub_080113A8(void *a, void *p);
extern void sub_08011368(void *a,  void *p);
extern void sub_08014588(s32 v, s32 w);
extern void invokeScriptStep(void *a, void *b, s32 c);

void sub_0803CE00(u8 *o)
{
    u8 *a;
    u8 *b;
    u8 *p;
    s32 bits;
    s32 mask;
    u8 *temp;
    
    u8 *temp3;

    do {
    temp3 = *(u8 **)(o + 0x38);
    a = temp3;
    temp = a;
    a = temp;
    b = *(u8 **)(o + 0x3C);
    p = b + 0x34;
    } while (0);
    { u8 *__fence_a; do { do { __fence_a = a; } while (0); } while (0); do { sub_080113A8(__fence_a, p); } while (0); }
    do { if ((*(u8 *)p & 2) == 0) {
        return;
    } } while (0);
    loop_goto_1:
    {
 if ((*(u16 *)(a + 2) & (mask = 0x10)) != 0) {
        *(u32 *)(b + 0x10) = 160 << 9;
    } else {
        *(u32 *)(b + 0x10) = 0xFFFEC000;
    }
    }
    if (0)
    {
        goto loop_goto_1;
    }
    *(u32 *)(b + 0x14) = 0xFFFEA000;
    bits = *(s32 *)(b + 8);
    if ((*(u16 *)(a + 2) & mask) != 0) {
        mask = 128 << 12; bits += mask;
    } else {
        bits += 0xFFF00000;
    }
    *(u32 *)(b + 8) = bits;
    *(u32 *)(b + 0x0C) += 0x080CF3BC;
    { u8 *__fence_a; do { do { __fence_a = a; } while (0); } while (0); sub_08011368(__fence_a,  p); }
    do { sub_08014588(*(s32 *)(b + 0x28), 0x080CF3BC); } while (0);
    *(u8 *)(o + 0x19 + (*(s16 *)(o + 0x22) << 1)) = 0;
    invokeScriptStep(o + 0x18, o + 0x22, *(s32 *)0x08671BB0);
}

