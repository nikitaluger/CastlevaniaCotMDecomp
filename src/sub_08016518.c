void sub_08016518(void) {
    s32 *var_r1;

    var_r1 = (s32 *)0x020202B8;
    if (*(s32 *)0x020202B8 != 0x020202B8) {
        do {
            var_r1 = *var_r1;
        } while (*var_r1 != 0x020202B8);
    }
}
