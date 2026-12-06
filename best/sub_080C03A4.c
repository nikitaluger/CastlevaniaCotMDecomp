extern void sub_080C0614(s32);
extern void sub_080C076C(s32);
extern void sub_080C08D0(s32);
extern void sub_080C0A44(void *, s32, u8);
extern void sub_080C2F1C(s32, s32, s32);
extern void sub_080BF7C8(void);

void sub_080C03A4(void)
{
    u32 count;
    void *base;
    void *entry;
    s32 offset;
    void *node;

    sub_080C2F1C((s32)&sub_080BF7C8 & ~1, 0x030041D0, 0x04000100);
    sub_080C076C(0x03003090);
    sub_080C0614(0x030040D0);
    sub_080C08D0(0x83FC00);
    count = 0x90000U >> 0x10;
    if (count != 0) {
        base = (void *)0x08106DCC;
        entry = base;
        offset = 0;
        do {
            node = *(void **)entry;
            sub_080C0A44(node, *(s32 *)((u8 *)base + 4 + offset), *(u8 *)((u8 *)entry + 8));
            *(s32 *)((u8 *)node + 0x18) = 0x03003000;
            entry = (u8 *)entry + 0xC;
            offset += 0xC;
            count--;
        } while (count != 0);
    }
}
