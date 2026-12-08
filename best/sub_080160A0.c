void sub_080160A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *obj)
{
    u8 *dest;
    u16 flags;

    *(u16 *)(*(u8 **)(obj + 0x1C)) = *(u16 *)(obj + 2);
    flags = *(u16 *)(obj + 2);
    if ((flags & 0xF0) != 0) {
        if ((flags & 0x60) != 0) {
            dest = *(u8 *volatile *)(obj + 0x1C);
            *(s32 *)(dest + 4) = ((*(s32 *)(obj + 0xC) - (*(s32 *)(obj + 4) + *(s32 *)(obj + 0x14))) + ((arg0 & 0xFFFF0000) - (arg2 & 0xFFFF0000)));
            *(s32 *)(dest + 8) = (arg1 & 0xFFFF0000) - (arg3 & 0xFFFF0000);
        } else {
            dest = *(u8 *volatile *)(obj + 0x1C);
            *(s32 *)(dest + 4) = (arg0 & 0xFFFF0000) - (arg2 & 0xFFFF0000);
            *(s32 *)(dest + 8) = ((*(s32 *)(obj + 0x10) - (*(s32 *)(obj + 8) + *(s32 *)(obj + 0x18))) + ((arg1 & 0xFFFF0000) - (arg3 & 0xFFFF0000)));
        }
    } else {
        dest = *(u8 *volatile *)(obj + 0x1C);
        *(s32 *)(dest + 4) = ((*(s32 *)(obj + 0xC) - (*(s32 *)(obj + 4) + *(s32 *)(obj + 0x14))) + ((arg0 & 0xFFFF0000) - (arg2 & 0xFFFF0000)));
        *(s32 *)(dest + 8) = ((*(s32 *)(obj + 0x10) - (*(s32 *)(obj + 8) + *(s32 *)(obj + 0x18))) + ((arg1 & 0xFFFF0000) - (arg3 & 0xFFFF0000)));
    }
    *(s32 *)(dest + 0xC) = arg0 - arg2;
    *(s32 *)(dest + 0x10) = arg1 - arg3;
}
