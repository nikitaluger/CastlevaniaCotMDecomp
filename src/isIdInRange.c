s32 isIdInRange(u32 arg0)
{
    u32 r;

    r = 0;
    if (*(u32 *)0x02025B7C <= arg0 && arg0 < *(u32 *)0x02025B78) {
        r = 1;
    }
    return r;
}
