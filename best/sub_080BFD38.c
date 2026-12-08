extern void ld_r3_tp_adr_i(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void sub_080BFD38(s32 arg0, u8 *arg1, s32 arg2, s32 arg3) {
    ld_r3_tp_adr_i(arg0, arg1, arg2, arg3);
    if (arg1[0x18] != arg3) {
        arg1[0x18] = arg3;
        arg1[0] |= 0x0F;
    }
}
