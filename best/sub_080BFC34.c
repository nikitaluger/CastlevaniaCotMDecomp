
void sub_080BFC34(s32 arg0, u8 *arg1) {
    s32 n = arg1[2];
    if (n != 0) {
        u32 *p;
        n--;
        arg1[2] = n;
        p = (u32 *)arg1;
        p[0x10] = p[0x11 + n];
    }
}
