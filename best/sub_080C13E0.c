void sub_080C13E0(u8 *arg0)
{
    u8 v;

    do { arg0[0x1A] = 0; } while (0);
    do { arg0[0x16] = 0; } while (0);
    v = arg0[0x18];
    if (v == 0)
        v = 0x0C;
    else
        v = 0x03;
    arg0[0] |= v;
}
