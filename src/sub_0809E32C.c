extern void sub_08011528(void);
struct AnimFrame { u8 pad[2]; u16 value; };
void sub_0809E32C(void *unused, u8 *arg1, u8 *arg2, u8 *arg3) {
    sub_08011528();
    if ((((struct AnimFrame *)((u8 *)*(*(s32 **)(arg1 + 8)) + (*(s16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1)) * 4 - 4))->value) != (*(u16 *)(arg3 + 0x3E))) {
        switch ((((struct AnimFrame *)((u8 *)*(*(s32 **)(arg1 + 8)) + (*(s16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1)) * 4 - 4))->value)) {
        case 0x24:
            *(s32 *)(arg2 + 0xC) += 0x20000;
            break;
        case 0x2A:
            *(s32 *)(arg2 + 0xC) += 0xFFFE0000;
            break;
        case 0x27:
            if ((*(u16 *)(arg3 + 0x3E)) == 0x24) {
                *(s32 *)(arg2 + 0xC) += 0xFFFE0000;
            } else {
                *(s32 *)(arg2 + 0xC) += 0x20000;
            }
            break;
        }
        *(u16 *)(arg3 + 0x3E) = ((struct AnimFrame *)((u8 *)*(*(s32 **)(arg1 + 8)) + (*(s16 *)(arg1 + 0xE) + *(u8 *)(arg1 + 1)) * 4 - 4))->value;
    }
}
