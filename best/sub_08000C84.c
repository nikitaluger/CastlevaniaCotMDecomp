void *sub_08000C84(void **list)
{
    void *r;

    if (*list != 0) {
        r = *(void **)((u8 *)*list + 4);
        *(void **)((u8 *)*list + 4) = 0;
        *list = *(void **)*list;
    } else {
        r = 0;
    }
    return r;
}
