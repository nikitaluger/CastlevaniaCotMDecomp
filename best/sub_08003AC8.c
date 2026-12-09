extern void sub_08003DDC(u8 *);
extern void sub_08004314(u8 *);
extern s32 _call_via_r1(u32, s32);

void sub_08003AC8(void)
{
    u8 *base;
    u8 *rec;
    u16 *oam;
    u32 idx;
    s32 x;
    s32 y;
    s32 s;
    s32 c;
    s32 a;
    s32 sn;
    s32 t;

    base = (u8 *)0x02021E90;
    if (*(s32 *)(base + 0x125C) < 0) {
        *(u16 *)0x03000830 = *(u16 *)0x03000830 & 0xF0FF;
        return;
    }
    *(u16 *)0x03000830 = (*(u16 *)0x03000830 & 0xFFF8) | (u16) * (s32 *)(base + 0x125C);
    oam = (u16 *)0x03000830;
    idx = 0;
    for (rec = base + 0x1260; rec < base + 0x1360; rec += 0x40) {
        if ((*(u16 *)rec & 0x8000) != 0) {
            if ((*(u16 *)rec & 0x1000) == 0) {
                if ((*(u16 *)rec & 0x4000) != 0) {
                    sub_08004314(rec);
                } else {
                    sub_08003DDC(rec);
                }
            }
            x = (s32)((*(u32 *)(rec + 24) + 0x8000) >> 16) - *(s16 *)(rec + 0x24);
            y = (s32)((*(u32 *)(rec + 28) + 0x8000) >> 16) - *(s16 *)(rec + 0x26);
            if ((*(u16 *)rec & 0x2000) != 0) {
                *(u16 *)0x03000830 = *(u16 *)0x03000830 & ~(0x100u << idx);
            } else {
                *(u16 *)0x03000830 = *(u16 *)0x03000830 | (0x100u << idx);
            }
            switch (idx) {
            case 0:
                oam[11] = *(u16 *)(rec + 2);
                oam[15] = (u16)x;
                oam[16] = (u16)y;
                break;
            case 1:
                oam[12] = *(u16 *)(rec + 2);
                oam[17] = (u16)x;
                oam[18] = (u16)y;
                break;
            case 2:
                oam[13] = *(u16 *)(rec + 2);
                oam[19] = (u16)x;
                oam[20] = (u16)y;
                if ((*(u16 *)rec & 0x900) == 0x100) {
                    a = 0x01000000;
                    c = _call_via_r1(a, *(s32 *)0x08671BFC);
                    c = c * *(u32 *)(rec + 0x28);
                    sn = _call_via_r1(a, *(s32 *)0x08671BFC);
                    s = *(s16 *)(rec + 0x38);
                    oam[23] = (u16)((_call_via_r1((u32)(s + 0x4000), *(s32 *)0x08671BFC) * c) >> 16);
                    oam[24] = (u16)((_call_via_r1((u32)s, *(s32 *)0x08671BFC) * c) >> 16);
                    oam[25] = (u16)((_call_via_r1((u32)s, *(s32 *)0x08671BFC) * -sn) >> 16);
                    oam[26] = (u16)((_call_via_r1((u32)(s + 0x4000), *(s32 *)0x08671BFC) * sn) >> 16);
                    t = *(s16 *)(rec + 0x34) << 8;
                    t -= oam[23] * *(s16 *)(rec + 0x30);
                    t -= oam[24] * *(s16 *)(rec + 0x36);
                    oam[27] = (u16)(t >> 16);
                    oam[28] = (u16)t;
                }
                break;
            case 3:
                oam[14] = *(u16 *)(rec + 2);
                oam[21] = (u16)x;
                oam[22] = (u16)y;
                break;
            }
        }
        idx++;
    }
}
