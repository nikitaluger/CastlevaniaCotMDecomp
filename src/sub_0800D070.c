extern u8 D_020278D0[];
extern void startScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, s32);
struct SR3D070 { u8 _0[4]; u16 f4; u16 f6; };

void sub_0800D070(void *arg0) {
    u8 *e = arg0;
    struct SR3D070 *r3 = (struct SR3D070 *)0x03000830;
    u32 zero = 0;
    u8 *work;
    u8 *base;
    u8 *g;
    s32 *lit;
    s32 t;
    u8 v; u8 b; u32 tbl;
    r3->f4 = 0x3F53;
    g = D_020278D0;
    base = g + 0x67;
    t = *(s8 *)base;
    r3->f6 = t | ((16 - t) << 8);
    v = *base;
    if (*(s8 *)base == 0) {
        r3->f4 = 0;
        *(u8 *)((u8 *)((( *(s16 *)(e + 0x22)) << 1) + (s32)e + 0x19)) = zero;
        lit = (s32 *)0x08671BB0;
        work = e + 0x18;
        startScriptStep(work, e + 0x22, *lit);
        *(u8 *)((u8 *)((( *(s16 *)(e + 0x22)) << 1) + (s32)e + 0x19)) += 1;
        work += *(s16 *)(e + 0x22) << 1;
        b = *work;
        tbl = *(u32 *)(e + 0x14);
        sub_080C31E0(e, *(s32 *)((b << 2) + tbl));
    } else {
        *base = v - 2;
        if ((s8)(v - 2) < 0) *base = zero;
    }
}
