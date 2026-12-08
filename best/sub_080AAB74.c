extern s32 sub_08005820(s32);
extern s32 sub_080057F8(void);
extern s32 sub_080C31E0(void *, void *);
extern void sub_080AAB3C(s32, s32, s32);

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    Pair q[2];
} Block;

extern Block D_081021B4;
extern void *D_08671BFC;

s32 sub_080AAB74(u8 arg0)
{
    Block p;
    s32 sign;
    s32 v;
    u32 scale;
    s32 r;
    s32 x0;
    s32 x1;
    void **vtbl;

    p = D_081021B4;
    sign = -1;
    v = sub_08005820(0x80 << 4) + (0xF0 << 7);
    if ((sub_080057F8() & 1) != 0) {
        v = (0x80 << 8) - v;
        sign = 1;
    }
    scale = (u32)(sub_08005820(0x80 << 0xD) + (0xB0 << 0xE)) >> 8;
    vtbl = (void **)0x08671BFC;
    r = sub_080C31E0((void *)(v + (0x80 << 7)), *vtbl);
    x0 = p.q[arg0].a + ((r >> 8) * scale);
    r = sub_080C31E0((void *)v, *vtbl);
    x1 = p.q[arg0].b + ((r >> 8) * scale);
    sub_080AAB3C(x0, x1, sign);
    return 0;
}
