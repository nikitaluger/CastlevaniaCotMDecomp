void clearAttachedObjectAnimFlags(void **arg0)
{
    u32 i = 0;
    u32 zero = 0;
    void **p = arg0;
    do {
        void *o = *p++;
        *(u8 *)((u8 *)o + 1) = zero;
        i++;
    } while (i <= 4);
}
