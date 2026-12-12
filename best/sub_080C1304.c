

void sub_080C1304(u8 *obj, u16 mask, u16 value)
{
    u32 lock;
    u8 *rec;
    s32 count;
    u32 bit;
    u8 flag;

    lock = *(u32 *)(obj + 0x34);
    if (lock != 0x68736D53) {
        return;
    }
    *(u32 *)(obj + 0x34) = lock + 1;
    count = *(u8 *)(obj + 8);
    do { rec = *(u8 **)(obj + 0x2C); } while (0);
    bit = 1;
    if (count > 0) {
        do {
            if ((mask & bit) != 0) {
                flag = *(u8 *)rec;
                if ((flag & 0x80) != 0) {
                    *(u8 *)(rec + 11) = (u8)((s16)value >> 8);
                    *(u8 *)(rec + 13) = (u8)value;
                    *(u8 *)rec = flag | 12;
                }
            }
            count--;
            do { do { do { rec += 0x50; } while (0); } while (0); } while (0);
            bit <<= 1;
        } while (count > 0);
    }
    *(u32 *)(obj + 0x34) = 0x68736D53;
}


