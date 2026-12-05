void *sub_08000DC4(void **list)
{
    void *head = *list;

    if (head != 0) {
        *list = *(void **)((u8 *)head + 0xC);
        *(void **)((u8 *)head + 0xC) = 0;
    }
    return head;
}
