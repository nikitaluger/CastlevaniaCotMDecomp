extern s32 sub_08005910(s32, s32);
extern void sub_080269A8(void *, s32);
extern void sub_080C31E4(void *, void *, s32);

typedef struct Rec_sub_08026520_state {
    u8 pad0[0x1];
    u8 m1;
    u8 pad2[0x2];
    s32 m4;
} Rec_sub_08026520_state;
typedef struct Rec_sub_08026520_pDC {
    u8 pad0[0x4];
    s32 m4;
    s32 m8;
    s32 mC;
    s32 m10;
    s32 m14;
    s16 m18;
    u16 m1A;
    s32 m1C;
    s32 m20;
    s32 m24;
    s32 m28;
} Rec_sub_08026520_pDC;
typedef struct Rec_sub_08026520_p48 {
    u8 pad0[0x18];
    s32 m18;
    u8 pad1C[0x4C];
    s32 m68;
    s32 m6C;
} Rec_sub_08026520_p48;
typedef struct Rec_sub_08026520_slot {
    u8 pad0[0x19];
    u8 m19;
} Rec_sub_08026520_slot;
void sub_08026520(void *arg0)
{
    u8 *self;
    u8 *work;
    Rec_sub_08026520_state *state;
    Rec_sub_08026520_p48 *p48;
    Rec_sub_08026520_pDC *pDC;
    u8 *g;
    s32 mask;
    u32 off1750;
    u32 off174C;
    s32 a;
    s32 b;
    s32 value;
    s32 zero;
    u32 slotOff;
    Rec_sub_08026520_slot *slot;
    u32 *callback;
    u8 *temp;

    temp = (u8 *)arg0;
    self = temp;
    work = *(u8 **)(self + 0x3C);
    state = work + 0x34;
    p48 = work + 0x48;
    if (state->m1 == 2 && state->m4 == 1) {
        pDC = work + 0xDC;
        mask = 0xA0 << 0x0A;
        *(s32 *)pDC = mask;
        g = (u8 *)0x02025FF0;
        off1750 = 0x1750;
        a = *(s32 *)(g + off1750) - *(s32 *)(work + 0x0C);
        off174C = 0x174C;
        b = *(s32 *)(g + off174C) - *(s32 *)(work + 0x08);
        value = sub_08005910(a, b);
        pDC->m4 = value;
        zero = 0;
        pDC->m8 = zero;
        pDC->mC = mask;
        pDC->m10 = zero;
        pDC->m14 = 0x80 << 1;
        pDC->m1C = 0x78;
        pDC->m20 = 0xC0 << 6;
        pDC->m1A = pDC->m1A | 0x18;
        pDC->m18 = zero;
        pDC->m24 = zero;
        pDC->m28 = zero;
        p48->m68 = *(s32 *)(work + 0x08);
        p48->m6C = *(s32 *)(work + 0x0C);
        p48->m18 = 0xC0 << 8;
        sub_080269A8(self, 0x10);
        slotOff = (*(s16 *)(self + 0x22)) * 2;
        slot = (u8 *)(slotOff + (u32)self);
        slot->m19 = zero;
        callback = (u32 *)0x08671BB0;
        sub_080C31E4(self + 0x18, self + 0x22, *callback);
    }
}
