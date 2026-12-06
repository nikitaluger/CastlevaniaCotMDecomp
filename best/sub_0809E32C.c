extern void sub_08011528(void);

void sub_0809E32C(void *unused, u8 *arg1, u8 *arg2, u8 *arg3) {
    u16 first;
    u16 current;
    u32 **slot;
    u32 **slot_b1;
    u8 *base;
    u8 *base_b1;
    u8 *entry;
    u8 *entry_b1;
    s32 idx;

    sub_08011528();
    slot = (u32 **)(arg1 + 8);
    idx = (s16)*(u16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1);
    base = (u8 *)*slot;
    entry = base + idx * 4 - 4;
    first = *(u16 *)(entry + 2);
    current = *(u16 *)(arg3 + 0x3E);
    if (first != current) {
        if (first != 0x27) {
            if ((s32)first <= 0x27) {
                if (first == 0x24) {
                    *(s32 *)(arg2 + 0xC) = *(s32 *)(arg2 + 0xC) + 0x20000;
                }
            } else if (first == 0x2A) {
                *(s32 *)(arg2 + 0xC) = *(s32 *)(arg2 + 0xC) + 0xFFFE0000;
            }
        } else if (current == 0x24) {
            *(s32 *)(arg2 + 0xC) = *(s32 *)(arg2 + 0xC) + 0xFFFE0000;
        } else {
            *(s32 *)(arg2 + 0xC) = *(s32 *)(arg2 + 0xC) + 0x20000;
        }
        slot_b1 = (u32 **)(arg1 + 8);
        idx = (s16)*(u16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1);
        base_b1 = (u8 *)*slot_b1;
        entry_b1 = base_b1 + idx * 4 - 4;
        *(u16 *)(arg3 + 0x3E) = *(u16 *)(entry_b1 + 2);
    }
}
