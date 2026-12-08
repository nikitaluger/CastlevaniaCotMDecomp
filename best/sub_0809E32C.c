extern void sub_08011528(void);
struct AnimFrame { u8 pad[2]; u16 value; };
void sub_0809E32C(void *unused, u8 *arg1, u8 *arg2, u8 *arg3) {
    s32 *frameTable;
    s32 idx;
    s32 first;
    s32 current;
    sub_08011528();
    frameTable = *(s32 **)(arg1 + 8);
    idx = *(s16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1);
    first = ((struct AnimFrame *)((u8 *)*frameTable + idx * 4 - 4))->value;
    current = *(u16 *)(arg3 + 0x3E);
    if (first != current) {
        switch (first) {
        case 0x24:
            *(s32 *)(arg2 + 0xC) += 0x20000;
            break;
        case 0x2A:
            *(s32 *)(arg2 + 0xC) += 0xFFFE0000;
            break;
        case 0x27:
            if (current == 0x24) {
                *(s32 *)(arg2 + 0xC) += 0xFFFE0000;
            } else {
                *(s32 *)(arg2 + 0xC) += 0x20000;
            }
            break;
        }
        frameTable = *(s32 **)(arg1 + 8);
        idx = *(s16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1);
        *(u16 *)(arg3 + 0x3E) = ((struct AnimFrame *)((u8 *)*frameTable + idx * 4 - 4))->value;
    }
}
