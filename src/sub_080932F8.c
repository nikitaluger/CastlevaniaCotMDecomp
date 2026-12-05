
extern u16 D_020279E8;

s32 sub_080932F8(void)
{
    s16 v = (s16)D_020279E8 - 3;
    switch (v) {
    case 0:
        return 0;
    case 4:
        return 1;
    case 1:
    case 2:
        return 2;
    case 6:
        return 3;
    case 12:
        return 4;
    default:
        return -1;
    }
}
