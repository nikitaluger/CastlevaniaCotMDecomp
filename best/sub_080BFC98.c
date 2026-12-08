s32 sub_080BFBEC(void *arg0, u8 *arg1);

void sub_080BFC98(void *arg0, u8 *arg1)
{
    s32 v = sub_080BFBEC(arg0, arg1);

    arg1[0xA] = (u8)v;
    arg1[0] |= 0xC;
}
