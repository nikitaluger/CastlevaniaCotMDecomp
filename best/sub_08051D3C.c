extern s32 sub_080C31E0(s32, s32);

void sub_08051D3C(u8 *arg0, u8 *work, s32 angle, s32 flag)
{
    u8 * volatile sp0;
    volatile s32 sp4;
    volatile s32 sp8;
    volatile s32 spC;
    u8 * volatile sp10;
    u8 * volatile sp14;
    u8 * volatile sp18;
    volatile s32 sp1C;
    s32 *p30;
    s32 loopAngle;
    s32 phase;
    s32 i;
    s32 trig;
    s32 scaled;
    s32 value;

    sp0 = arg0;
    sp4 = flag;
    spC = -(s32)(*(s8 *)(arg0 + 0x6C) << 0x11);
    loopAngle = angle << 8;
    *(s32 *)(work + 8) = *(s32 *)(work + 0) + spC;
    sp8 = *(s32 *)(work + 4) + (s32)0xFFEE0000;
    *(s32 *)(work + 0x2C) = sp8;
    sp14 = arg0 + 0x6C;
    sp18 = work + 8;
    sp10 = work + 0x2C;
    sp1C = 4;
    phase = 0;
    p30 = (s32 *)(work + 0x30);
    for (i = 7; i >= 0; i--) {
        trig = sub_080C31E0(loopAngle, *(s32 *)0x08671BFC);
        value = (s32)*(s8 *)((u8 *)sp0 + 0x6C) * ((phase >> 8) * (trig >> 8));
        *(s32 *)((u8 *)sp18 + sp1C) = value + *(s32 *)(work + 0) + spC;
        trig = sub_080C31E0(loopAngle + 0x4000, *(s32 *)0x08671BFC);
        scaled = (trig << 1) + trig;
        scaled <<= 1;
        if (scaled < 0) {
            value = sp8 + scaled;
        } else {
            value = sp8 - scaled;
        }
        *(s32 *)((u8 *)sp10 + sp1C) = value;
        sp8 = *p30;
        loopAngle += 0xE00;
        if (sp4 != 0) {
            phase += 0x30000;
        } else {
            phase += 0x24000;
        }
        p30++;
        sp1C += 4;
    }
    if (sp4 != 0) {
        s32 *dst = (s32 *)((u8 *)sp18 + 4);
        s32 *src = (s32 *)((u8 *)sp10 + 4);
        s32 sign = *(s8 *)sp14;
        for (i = 7; i >= 0; i--) {
            value = *src++;
            value = ((value + 0x120000 - *(s32 *)(work + 4)) >> 2) * sign;
            *dst++ -= value;
        }
    }
}
