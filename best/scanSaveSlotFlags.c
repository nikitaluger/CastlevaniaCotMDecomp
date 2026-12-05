
s32 sub_080103F0(u8 slot);

void scanSaveSlotFlags(void *arg0, u8 *arg1)
{
    u32 zero = 0;
    u8 *flagByte;
    u32 i;
    u32 one;

    *(u32 *)((u8 *)arg0 + 0x6C) = zero;
    flagByte = arg1 + 0x638;
    *flagByte = (u8)zero;
    i = 0;
    one = 1;
    for (; i <= 7; i++) {
        if (sub_080103F0((u8)i) != 0) {
            *flagByte = (u8)one;
            *(u32 *)((u8 *)arg0 + 0x6C) |= one << i;
        }
    }
}
