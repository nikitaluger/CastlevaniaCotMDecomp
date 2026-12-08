/* Control: same shape with the guard calls removed, to prove how much of the mismatch
 * is the call sequence rather than the addressing arithmetic. */
void sub_080BFCAC(u8 *o, u8 *ctx)
{
    u8 *p;
    u8 *e;
    u32 b;

    p = *(u8 **)(ctx + 0x40);
    b = *p;
    *(u8 **)(ctx + 0x40) = p + 1;

    e = (u8 *)(*(u32 *)(o + 0x30) + b * 12);
    *(u32 *)(ctx + 0x24) = *(u32 *)(e + 0);
    *(u32 *)(ctx + 0x28) = *(u32 *)(e + 4);
    *(u32 *)(ctx + 0x2C) = *(u32 *)(e + 8);
}
