void sub_080C3A48(u16 *base, u16 *end)
{
    s16 idx = *(s16 *)end;
    u16 *p = base + idx;
    (*p)--;
    p++;
    while (p < end) {
        *p = 0;
        p++;
    }
}
