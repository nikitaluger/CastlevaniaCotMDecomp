void sub_08000DE0(void **arg0, void *arg1)
{
    void *p = *arg0;

    if (p != 0) {
        while (*(void **)((u8 *)p + 0xC) != 0) {
            p = *(void **)((u8 *)p + 0xC);
        }
        *(void **)((u8 *)p + 0xC) = arg1;
    } else {
        *arg0 = arg1;
    }
}
