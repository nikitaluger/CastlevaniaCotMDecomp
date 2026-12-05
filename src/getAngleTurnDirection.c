s32 getAngleTurnDirection(s32 arg0, s32 arg1)
{
    s32 a;
    s32 b;
    s32 d1;
    s32 d2;

    a = arg0 & 0xFFFF;
    b = arg1 & 0xFFFF;
    if (a == b) {
        return 0;
    }
    d1 = (a - b) & 0xFFFF;
    d2 = (b - a) & 0xFFFF;
    if (d1 > d2) {
        return 1;
    }
    return -1;
}
