extern u16 D_086600A4[];

s32 sub_080C3B80(s32 arg0)
{
    s32 a = arg0;
    s32 orig = a;

    if (a < 0)
        a = -a;
    if (a <= 0xFFF)
        a = D_086600A4[a];
    else
        a = 0x10;
    if (orig < 0)
        a = -a;
    return a;
}
