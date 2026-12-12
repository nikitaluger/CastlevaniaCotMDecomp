void sub_080C13E0(u8 *arg0)
{
    u8 v_1;
    u8 v_2;

    do {  do { arg0[0x1A] = 0; } while (0); } while (0);
    do { v_1 = 0; arg0[0x16] = v_1; } while (0);
    v_2 = arg0[0x18];
    if (v_2 == 0)
        v_2 = 0x0C;
    else
        v_2 = 0x03;
    arg0[0] |= v_2;
}
