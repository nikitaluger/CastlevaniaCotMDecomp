void sub_080C0270(s32 a, u8 *self)
{
    u8 *buf;
    u32 v;
    u8 *node;
    u32 m40;
    u32 m83;
    u32 lim;
    buf = *(u8 **)(self + 0x40);
    v = *buf;
    lim = 0x80;
    if (v >= lim) goto reload;
    self[5] = v;
    buf++;
    *(u8 **)(self + 0x40) = buf;
    goto done;
reload:
    v = self[5];
done:
    node = *(u8 **)(self + 0x20);
    if (!node) goto end;
    m83 = 0x83;
    m40 = 0x40;
loop:
    buf = (u8 *) (u32) *node;
    do { if ((m83 & (u32) buf) == 0) goto next; } while (0);
    if ((m40 & (u32) buf) == 0) {
        if (node[0x11] == v) {
            *node = (u32) buf | 0x40;
            goto end;
        }
    }
next:
    node = *(u8 **)(node + 0x34);
    if (node) goto loop;
end:
    ;
}
