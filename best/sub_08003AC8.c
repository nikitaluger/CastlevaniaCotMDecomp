extern void sub_08003DDC(u8 *);
extern void sub_08004314(u8 *);
extern s32 _call_via_r1(u32, s32);

void sub_08003AC8(void)
{
    u16 __repair_narrow_0;
    u16 __repair_narrow_1;
    u8 *base;
    u8 *rec;
    u16 *oam;
    u32 idx;
    s32 x;
    u16 y;
    s32 s;
    s32 c_1;
s32 __repair_result_c_1;
    s32 c_2;
    s32 a;
    s32 sn;
    s32 t;
  s32 t_web;

    base = (u8 *)0x02021E90;
    if (*(s32 *)(base + 0x125C) < 0) {
        *(u16 *)0x03000830 = *(u16 *)0x03000830 & 0xF0FF;
        return;
    }
    *(u16 *)0x03000830 = (*(u16 *)0x03000830 & 0xFFF8) | (u16) * (s32 *)(base + 0x125C);
    oam = (u16 *)0x03000830;
    idx = 0;
    { u8 *__fence_base; __fence_base = base; rec = (void *)(__fence_base); rec = (void *)((char *)rec + (s32)(0x1260)); }
    loop_goto_1:
    if (1)
    {
        if (rec < base + 0x1360) {
            if ((*(u16 *)rec & 0x8000) != 0) {
                if ((*(u16 *)rec & 0x1000) == 0) {
                    if ((*(u16 *)rec & 0x4000) == 0) {
                        sub_08003DDC(rec);
                    } else {
                        sub_08004314(rec);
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
                    __repair_narrow_0 = (u16) x;
                    oam[15] = __repair_narrow_0;
                    __repair_narrow_1 = y;
                    oam[16] = __repair_narrow_1;
                    break;
                case 1:
                    oam[12] = *(u16 *)(rec + 2);
                    oam[17] = (u16)x;
                    oam[18] = y;
                    break;
                case 2:
                    oam[13] = *(u16 *)(rec + 2);
                    oam[19] = (u16)x;
                    oam[20] = y;
                    do { if ((*(u16 *)rec & 0x900) == 0x100) {
                        a = 0x01000000;
                        __repair_result_c_1 = _call_via_r1(a, *(s32 *)0x08671BFC);
                        sn = _call_via_r1(a, *(s32 *)0x08671BFC);
                        c_1 = *(s16 *)(rec + 0x38);
                        t = *(u32 *)(rec + 0x28); do { c_2 = __repair_result_c_1 * t; } while (0);
                        oam[23] = (u16)((_call_via_r1((u32)(c_1 + 0x4000), *(s32 *)0x08671BFC) * c_2) >> 16);
                        oam[24] = (u16)((_call_via_r1((u32)c_1, *(s32 *)0x08671BFC) * c_2) >> 16);
                        oam[25] = (u16)((_call_via_r1((u32)c_1, *(s32 *)0x08671BFC) * -sn) >> 16);
                        oam[26] = (u16)((_call_via_r1((u32)(c_1 + 0x4000), *(s32 *)0x08671BFC) * sn) >> 16);
                        c_1 = *(s16 *)(rec + 0x34); s = *(s16 *)(rec + 0x36);
                        t_web = c_1 << 8;
                        t_web -= oam[23] * *(s16 *)(rec + 0x30); t_web -= oam[24] * s;
                        oam[27] = (u16)(t_web >> 16);
                        oam[28] = (u16)t_web;
                    } } while (0);
                    break;
                case 3:
                    oam[14] = *(u16 *)(rec + 2);
                    oam[21] = (u16)x;
                    oam[22] = y;
                    break;
                }
            }
            rec += 0x40;
            idx++;
        } else {
            goto loop_goto_end_1;
        }
        goto loop_goto_1;
    }
    loop_goto_end_1:;
}
