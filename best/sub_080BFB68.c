void sub_080BFB68(void *arg0) {
    void *head = *(void **)((u8 *)arg0 + 0x2C);
    if (head != NULL) {
        void *nxt = *(void **)((u8 *)arg0 + 0x34);
        void *prev = *(void **)((u8 *)arg0 + 0x30);
        if (prev != NULL)
            *(void **)((u8 *)prev + 0x34) = nxt;
        else
            *(void **)((u8 *)head + 0x20) = nxt;
        if (nxt != NULL)
            *(void **)((u8 *)nxt + 0x30) = prev;
        *(void **)((u8 *)arg0 + 0x2C) = NULL;
    }
}
