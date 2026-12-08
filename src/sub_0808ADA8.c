extern void sub_08003A6C(void *a, s32 b, void *c);
extern void startScriptStep(void *a, void *b, s32 c);
extern void sub_0806D588(void *w, void *slot);

void sub_0808ADA8(u8 *o)
{
    u8 *s;
    u8 *a;
    u32 *p;
    s32 *t;

    s = *(u8 **)(o + 0x6C);
    a = *(u8 **)(o + 0x38);
    p = (u32 *)(s + 4);
    p[11] += 1;
    p[1] += 192 << 10;
    if ((s32)p[1] > 0x0089FFFF) {
        p[1] = 138 << 16;
        *(u32 *)(a + 0x24) = 0x086348BC;
        sub_08003A6C(s + 0x20, 0, (void *)0x08634AB4);
        *(u8 *)(o + 0x19 + (*(s16 *)(o + 0x22) << 1)) = 0;
        t = (s32 *)0x08671BB0;
        startScriptStep(o + 0x18, o + 0x22, *t);
    }
    if ((p[11] & 2) != 0) {
        *(u8 *)(a + 0x2A) = 0x40 | *(u8 *)(a + 0x2A);
    } else {
        *(u8 *)(a + 0x2A) &= 0xBF;
    }
    sub_0806D588(a, p);
}
