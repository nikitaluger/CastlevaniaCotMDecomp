void sub_080BFB68(void *arg0) {
    void *head;
    void **temp;
    do { head = *(void **)((u8 *)arg0 + 0x2C); } while (0);
    if (head != NULL) {
        void *nxt;
        void *prev;
        nxt = *(void **)((u8 *)arg0 + 0x34);
        loop_goto_1:
        {
 prev = *(void **)((u8 *)arg0 + 0x30);
        }
        if (0)
        {
            goto loop_goto_1;
        }
        if (prev != NULL)
            *(void **)((u8 *)prev + 0x34) = nxt;
        else
            *(void **)((u8 *)head + 0x20) = nxt;
        if (nxt != NULL)
            *(void **)((u8 *)nxt + 0x30) = prev;
        temp = (void **)((u8 *)arg0 + 0x2C);
        *temp = NULL;
    }
}
