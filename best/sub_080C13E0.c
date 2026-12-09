void sub_080C13E0(u8 *arg0)
{
    u8 w;
    u8 v;

    do { w = 0; arg0[0x1A] = w; } while (0);
    do { v = 0; arg0[0x16] = v; } while (0);
    v = arg0[0x18];
    if (v == 0)
        v = 0x0C;
    else
        v = 0x03;
    arg0[0] |= v;
}
