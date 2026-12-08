extern void sub_08011368(void *a, void *q, s32 n, s32 m);
extern s32 sub_08014964(s32 v);
extern s32 sub_08014114(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sub_08014900(s32 v);
extern s32 sub_08005820(s32 v);
extern void startScriptStep(void *a, void *b, s32 c);

void sub_0805977C(u8 *o)
{
    u8 *a;
    u8 *b;
    u8 *q;
    u8 *p;
    s32 *tp;
    s32 zero;
    s32 v8;
    s32 vc;

    a = *(u8 **)(o + 0x38);
    b = *(u8 **)(o + 0x3C);
    q = b + 0x34;
    p = b + 0x48;
    sub_08011368(a, q, 0, 1);
    if (sub_08014964(*(s32 *)(b + 0x0C)) <= 0) {
        goto L;
    }
    v8 = *(s32 *)(b + 8);
    vc = *(s32 *)(b + 0x0C);
    zero = 0;
    if (sub_08014114(v8, vc, 0, 0, zero, 8) != 1) {
        goto L;
    }
    if (sub_08014900(*(s32 *)(b + 8)) > 0x002FFFFF) {
        goto L;
    }
    *(u8 *)(o + 0x19 + (*(s16 *)(o + 0x22) << 1)) = zero;
    tp = (s32 *)0x08671BB0;
    startScriptStep(o + 0x18, o + 0x22, *tp);
    return;

L:
    *(u16 *)(p + 4) -= 1;
    if (*(s16 *)(p + 4) >= 0) {
        return;
    }
    *(u32 *)(b + 0x10) = (*(s32 *)(b + 8) > *(s32 *)(p)) ? 0xFFFFE000 : (128 << 6);
    *(u16 *)(p + 4) = sub_08005820(101) + 120;
}
