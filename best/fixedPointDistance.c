
extern s32 getAngleFromDelta(s32 arg0, s32 arg1);
extern s32 sub_080C31E0(s32 angle, u32 table);
extern u32 gTrigFuncTable;

s32 fixedPointDistance(s32 arg0, s32 arg1)
{
    s32 x;
    s32 y;
    s32 shift;
    s32 angle;
    s32 a;
    s32 b;

    x = arg0;
    if (x < 0)
        x = -x;
    y = arg1;
    if (y < 0)
        y = -y;

    shift = 0x10;
    if ((u32)x < (u32)y) {
        if (x & 0xFF800000) {
            do {
                shift--;
                x = (u32)x >> 1;
                y = (u32)y >> 1;
            } while (x & 0xFF800000);
        }
    } else {
        while (y & 0xFF800000) {
            shift--;
            x = (u32)x >> 1;
            y = (u32)y >> 1;
        }
    }

    angle = getAngleFromDelta(y, x);
    a = sub_080C31E0(angle + 0x4000, gTrigFuncTable);
    b = sub_080C31E0(angle, gTrigFuncTable);

    while (shift != 0) {
        if (x & 0xFFFF0000)
            goto shift_down;
        if ((y & 0xFFFF0000) == 0)
            break;
    shift_down:
        x = (u32)x >> 1;
        y = (u32)y >> 1;
        shift--;
    }

    if (shift == 0) {
        return (u32)(a * x + b * y) >> shift;
    } else {
        u32 r1;
        r1 = ((u32)(a * x) >> 1) + ((u32)(b * y) >> 1);
        return r1 >> (shift - 1);
    }
}
