void activateRenderParts(void **arg0)
{
    u32 i;
    void **p;
    void *obj;
    u8 one;

    i = 0;
    one = 1;
    p = arg0;
    do {
        obj = *p;
        p++;
        *(u8 *)((u8 *)obj + 1) = one;
        i++;
    } while (i <= 4);
}
