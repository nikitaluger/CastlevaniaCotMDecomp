/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce, tried by autopilot */
u16 *sub_08001534(s32 arg0, s32 arg1) {
    u32 temp_r0;
    u32 var_r2;

    var_r2 = arg1 + 0xBC;
    temp_r0 = *(u32 *)0x02025B74;
    if (var_r2 < temp_r0) {
loop_2:
        if ((0x3FFF & *(s32 *)var_r2) == (arg0 & 0x3FFF)) {
            return (u16 *) var_r2;
        }
        var_r2 += 0xBC;
        if (var_r2 >= temp_r0) {
            goto block_5;
        }
        goto loop_2;
    }
block_5:
    return NULL;
}
