extern u8 gCameraState[];
extern u8 D_020278D0[];
extern u8 D_080CAFA8[];
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, void *);

void sub_0800CDBC(u8 *self)
{
    u16 __repair_narrow_0;
    u8 *base = gCameraState;
    u8 *tbl = D_080CAFA8;
    u8 *r4;
    void **lit;
    u32 o;

    *(u16 *)(base + 0x1260) &= 0xDFFF;
    o = D_020278D0[0x64] * 4;
    __repair_narrow_0 = (u16) ((tbl[o + 1] << 8) | (tbl[o] << 2));
    *(u16 *)(base + 0x1262) = __repair_narrow_0;
    if (tbl[D_020278D0[0x64] * 4 + 2] == 0xFF) {
        *(u16 *)(base + 0x12A0) |= 0x2000;
    } else {
        *(u16 *)(base + 0x12A0) &= 0xDFFF;
        o = D_020278D0[0x64] * 4;
        *(u16 *)(base + 0x12A2) = (u16)((tbl[o + 3] << 8) | (tbl[o + 2] << 2));
    }
    D_020278D0[0x67] = 0;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    lit = (void **)0x08671BB0;
    r4 = self + 0x18;
    startScriptStep(r4, self + 0x22, *lit);
    (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19))++;
    r4 += *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + *(u8 *)r4 * 4));
}
