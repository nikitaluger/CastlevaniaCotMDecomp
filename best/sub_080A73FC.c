extern void sub_080C31E4(void *, void *, s32);

void sub_080A73FC(void *arg0) {
    u8 *self = arg0;
    s32 *field = (s32 *)(self + 0x3c);
    u8 *cmd = self + *(s16 *)(self + 0x22) * 2 + 0x19;
    if (*cmd == 8) {
        *(u8 *)((u8 *)field + 0xee) = 1;
    } else if (*cmd == 0x10) {
        *(u8 *)((u8 *)field + 0xee) = 0;
    }
}
