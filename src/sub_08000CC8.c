s32 sub_08000CC8(void **arg0, s32 arg1)
{
    void *p;

    p = *arg0;
    if (p != 0) {
        do {
            if (*(s32 *)((u8 *)p + 4) == arg1) {
                return 1;
            }
            p = *(void **)p;
        } while (p != 0);
    }
    return 0;
}
