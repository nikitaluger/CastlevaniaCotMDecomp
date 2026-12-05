void sub_080C3A20(u16 *base, u16 *end)
{
    s16 idx = *(s16 *)end;
    u16 *p = base + idx;
    u16 v = *p;
    *p = v + 1;
    *(u8 *)p = 0;
    p++;
    while (p < end) {
        *p = 0;
        p++;
    }
}
