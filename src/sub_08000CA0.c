void *sub_08000CA0(void **arg0)
{
    void *p;
    void *q;
    void *cur;
    void *r;

    p = *arg0;
    if (p == 0) {
        return 0;
    }
    q = (void *)arg0;
    cur = p;
    while (*(void **)cur != 0) {
        q = *(void **)cur;
        cur = q;
    }
    r = *(void **)((u8 *)cur + 4);
    *(void **)((u8 *)cur + 4) = 0;
    *(void **)q = 0;
    return r;
}
