extern u8 D_02025358[];
void sub_08010424(void) {
    u8 v = D_02025358[0xC]++;
    if (v > 3) D_02025358[0xC] = 1;
}
