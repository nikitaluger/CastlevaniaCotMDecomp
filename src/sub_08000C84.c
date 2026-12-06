void *sub_08000C84(void **list)
{
    void *head = *list;
    if (head == 0)
        return 0;
    {
        void *r = *(void **)((u8 *)head + 4);
        *(void **)((u8 *)head + 4) = 0;
        *list = *(void **)*list;
        return r;
    }
}
