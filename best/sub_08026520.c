extern s32 sub_08005910(s32, s32);
extern void sub_080269A8(void *, s32);
extern void sub_080C31E4(void *, void *, s32);

void sub_08026520(void *arg0)
{
    u8 *self;
    u8 *work;
    u8 *state;
    u8 *p48;
    u8 *pDC;
    u8 *g;
    s32 mask;
    u32 off1750;
    u32 off174C;
    s32 a;
    s32 b;
    s32 value;
    s32 zero;
    u32 slotOff;
    u8 *slot;
    u32 *callback;

    self = (u8 *)arg0;
    work = *(u8 **)(self + 0x3C);
    state = work + 0x34;
    p48 = work + 0x48;
    if (*(u8 *)(state + 0x01) == 2 && *(s32 *)(state + 0x04) == 1) {
        pDC = work + 0xDC;
        mask = 0xA0 << 0x0A;
        *(s32 *)pDC = mask;
        g = (u8 *)0x02025FF0;
        off1750 = 0x1750;
        a = *(s32 *)(g + off1750) - *(s32 *)(work + 0x0C);
        off174C = 0x174C;
        b = *(s32 *)(g + off174C) - *(s32 *)(work + 0x08);
        value = sub_08005910(a, b);
        *(s32 *)(pDC + 0x04) = value;
        zero = 0;
        *(s32 *)(pDC + 0x08) = zero;
        *(s32 *)(pDC + 0x0C) = mask;
        *(s32 *)(pDC + 0x10) = zero;
        *(s32 *)(pDC + 0x14) = 0x80 << 1;
        *(s32 *)(pDC + 0x1C) = 0x78;
        *(s32 *)(pDC + 0x20) = 0xC0 << 6;
        *(u16 *)(pDC + 0x1A) = *(u16 *)(pDC + 0x1A) | 0x18;
        *(s16 *)(pDC + 0x18) = zero;
        *(s32 *)(pDC + 0x24) = zero;
        *(s32 *)(pDC + 0x28) = zero;
        *(s32 *)(p48 + 0x68) = *(s32 *)(work + 0x08);
        *(s32 *)(p48 + 0x6C) = *(s32 *)(work + 0x0C);
        *(s32 *)(p48 + 0x18) = 0xC0 << 8;
        sub_080269A8(self, 0x10);
        slotOff = (*(s16 *)(self + 0x22)) * 2;
        slot = (u8 *)(slotOff + (u32)self);
        *(u8 *)(slot + 0x19) = zero;
        callback = (u32 *)0x08671BB0;
        sub_080C31E4(self + 0x18, self + 0x22, *callback);
    }
}
