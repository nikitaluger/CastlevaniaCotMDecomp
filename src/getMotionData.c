extern u8 D_02025368[];

void *getMotionData(void *arg0)
{
    u8 *p;
    u8 *q;
    u32 off = 0x94;
    void *r;

    q = D_02025368;
    p = *(u8 **)((u8 *)arg0 + 0xAC);
    q = q + off;
    if (*q == 5) {
        r = (void *)(0x081008CC + *(u16 *)(*(u8 **)((u8 *)p + 4) + 6) * 12);
    }
    return r;
}
