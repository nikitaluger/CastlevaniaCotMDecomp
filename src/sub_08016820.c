extern u8 gObjectRegistry[];
s32 sub_08016820(void)
{
    u8 *p = gObjectRegistry;
    return *(s8 *)(p + 1);
}
