void sub_080008A0(void *p, s32 n);

u8 *allocMotionTracker(void)
{
    u8 *slot;
    u32 mask;
  u32 key;
    s32 i;
    u8 *head;
    u8 *prev;
    u8 *zero;

    slot = (u8 *)0x0201E3A0;
    mask = 0x80;
    i = 0;
    key = mask;
    do {
        if ((key & *(u8 *)slot) == 0) {
            head = *(u8 **)0x0201E8A0;
            prev = 0;
            zero = 0;
            while (head != 0) {
                prev = head;
                head = *(u8 **)(prev + 0x10);
            }
            if (prev == 0) {
                *(u8 **)0x0201E8A0 = slot;
            } else {
                *(u8 **)(prev + 0x10) = slot;
            }
            sub_080008A0(slot, 0x14);
            *(u8 *)slot = (u8)(key | *(u8 *)slot);
            *(u8 **)(slot + 0x10) = zero;
            return slot;
        }
        i++;
        slot += 0x14;
    } while (i <= 0x3F);
    return 0;
}
