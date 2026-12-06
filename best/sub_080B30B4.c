s32 sub_08005820(s32 a);
void sub_080B3048(s32 a, s32 b, u16 c);

void sub_080B30B4(s32 arg0, s32 arg1, s32 *arg2)
{
    s32 sel;
    s32 off;
    s32 base;
    s32 t0;
    s32 t1;
    s32 x;
    s32 y;
    s32 z;

    sel = (u32)(~arg0 | -(~arg0)) >> 31;
    off = (arg1 << 4) + (sel << 5);
    base = 0x081028FC + off;
    t0 = arg2[2] + ((s32 *)base)[0];
    x = sub_08005820(((s32 *)base)[1] - ((s32 *)base)[0]) + t0;
    t0 = arg2[3] + ((s32 *)base)[2];
    y = sub_08005820(((s32 *)base)[3] - ((s32 *)base)[2]) + t0;
    base = 0x0810293C + (sel << 3);
    t0 = *(s32 *)base;
    t1 = *(s32 *)(base + 4);
    z = sub_08005820(t1 - t0) + t0;
    sub_080B3048(x, y, (u16)z);
}
