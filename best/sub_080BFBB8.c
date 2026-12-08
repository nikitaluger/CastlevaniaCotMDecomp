/* Third attempt: drop the callee to isolate whether the stack frame comes from the
 * call or from the loop itself. */
void sub_080BFBB8(u32 *dst)
{
    s32 n;
    u32 *src;

    src = (u32 *)0x0810C738;
    for (n = 0x24; n > 0; n--)
        *dst++ = *src++;
}
