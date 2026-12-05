void sub_08000D4C(void **arg0, void **arg1)
{
    void *q;
    void **head;

    *(void **)((u8 *)arg1 + 4) = arg0;
    *arg0 = arg1;
    if (arg1 != 0) {
        q = *arg1;
        head = arg1;
        while (q != 0) {
            arg1 = (void **)*arg1;
            q = *arg1;
        }
        *arg1 = head;
        *(void **)((u8 *)head + 4) = arg1;
    }
}
