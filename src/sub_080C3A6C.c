void sub_080C3A6C(u16 *base, u16 *end)
{
    s16 n = *(s16 *)end;
    u16 *p;

    if (n <= 0)
        return;
    p = base + (n - 1);
    (*p)--;
    p++;
    while (p < end) {
        *p = 0;
        p++;
    }
}
