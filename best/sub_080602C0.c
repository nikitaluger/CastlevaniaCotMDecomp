/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce, tried by autopilot */
s32 sub_080602C0(void) {
    s32 var_r3;

    if (8 & *(u8 *)0x020232EC) {
        var_r3 = 0x2E0;
    } else {
        var_r3 = 0x2A0;
    }
    *(s32 *)0x020232D8 = *(s32 *)0x020232DC + var_r3;
    *(s32 *)0x020232DC = (s32) *(s32 *)0x020232D8;
    *(s8 *)0x020232D3 = 0;
    *(s32 *)0x020232E4 += 1;
    return 0;
}
