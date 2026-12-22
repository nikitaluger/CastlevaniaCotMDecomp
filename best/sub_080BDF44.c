extern void postDisplaySprite(u32, u32, u32, u32, u32);
extern void sub_08004D74(void *);
extern void postDisplayEffect(void);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

void sub_080BDF44(u8 *obj)
{
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u32 f0;
    u32 f1;

    if (--*(u32 *)(obj + 0x6C) == 0) {
        *(u32 *)(obj + 0x6C) = 23;
        *(u32 *)(obj + 0x7C) = *(u32 *)(obj + 0x7C) + 1;
        if (*(u32 *)(obj + 0x7C) == 4) {
            *(u32 *)(obj + 0x7C) = 0;
        }
        f0 = *(u32 *)(0x08670744 + (*(u32 *)(obj + 0x7C) << 3));
        do { postDisplaySprite(1, f0, 0x0600F700, 0x900, 16);            dead_count_0++;
            dead_count_1++;
            dead_count_2++;
            dead_count_3++;
 } while (0);
    }
    if (--*(u32 *)(obj + 0x8C) == 0) {
        *(u32 *)(obj + 0x8C) = 31;
        f0 = *(u32 *)(obj + 0x9C); *(u32 *)(obj + 0x9C) = f0 + 1;
        if (*(u32 *)(obj + 0x9C) == 4) {
            *(u32 *)(obj + 0x9C) = 0;
        }
        f0 = *(u32 *)(0x08670740 + (*(u32 *)(obj + 0x9C) << 3));
        postDisplaySprite(1, f0, 0x0600C000, 0xC00, 16);
    }
}
