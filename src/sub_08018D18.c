void sub_08018D18(void *arg0) {
    s32 flag = 1 & *(u16 *)((u8 *)arg0 + 0x5C);
    if (flag == 0) {
        u8 *p = *(u8 **)((u8 *)arg0 + 0x8C);
        u8 *q = *(u8 **)(p + 0x3C) + 0x48;
        if (*(s32 *)(q + 0x30) == (s32)arg0) {
            *(s32 *)(q + 0x30) = flag;
        }
    }
}
