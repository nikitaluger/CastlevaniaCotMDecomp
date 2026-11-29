extern u32 sub_080C3824(u32, u32);
extern u32 sub_080C389C(u32, u32);

s64 sub_080C3218(u32 p0, u32 p1, u32 p2, u32 p3)
{
    u32 flag = 0;
    u32 alo;
    u32 ahi;
    u32 blo;
    u32 bhi;
u32 __repair_phase_bhi;
    u32 qlo;
u32 __repair_phase_qlo;
    u32 qhi;
    alo = p0; ahi = p1;
    blo = p2; __repair_phase_bhi = p3;
    if ((s32)ahi < 0) {
        u32 t = -alo;
        u32 h = -ahi;
        flag = ~flag;
        if (t != 0) h--;
        alo = t; ahi = h;
    }
    if ((s32)__repair_phase_bhi < 0) {
        u32 t = -blo;
        u32 h = -__repair_phase_bhi;
        flag = ~flag;
        if (t != 0) h--;
        blo = t; bhi = h;
    }
    {
        u32 d = blo, sh = 0, low16, rem1, rem2, x, y;
        const u8 *tab = (const u8 *)0x0865FFA4;
        if (d > 0xFFFF) { sh = 0x10; if (d > 0xFFFFFF) sh = 0x18; }
        else if (d > 0xFF) sh = 8;
        sh = 32 - (tab[d >> sh] + sh);
        if (sh != 0) {
            ahi = (ahi << sh) | (alo >> (32 - sh));
            alo = alo << sh;
            d = d << sh;
        }
        low16 = d & 0xFFFF;
        rem1 = sub_080C389C(ahi, d);
        x = sub_080C3824(ahi, d);
        y = (rem1 << 16) | (alo >> 16);
        if (y < x * low16) { x--; y += low16; if (y >= d && y >= x * low16) x--; y += low16; }
        y -= x * low16;
        rem2 = sub_080C389C(y, d);
        __repair_phase_qlo = sub_080C3824(y, d);
        y = (rem2 << 16) | (alo & 0xFFFF);
        if (y < __repair_phase_qlo * low16) { __repair_phase_qlo--; y += low16; if (y >= d && y >= __repair_phase_qlo * low16) __repair_phase_qlo--; }
        qhi = (x << 16) | __repair_phase_qlo;
        qlo = y;
    }
    if ((s32)flag < 0) {
        u32 t = -qlo;
        u32 h = -qhi;
        if (t != 0) h--;
        qlo = t; qhi = h;
    }
    return (s64)(((u64)qhi << 32) | qlo);
}
