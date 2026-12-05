
extern u8 gCameraState[];
void sub_080011D4(void)
{
    u8 *base = gCameraState;
    u32 *p118 = (u32 *)(base + 0x118);
    u32 *p11C = (u32 *)(base + 0x11C);
    u32 zero = 0;
    *p11C = zero;
    *p118 = zero;
    {
        u32 *p = (u32 *)(base + 0x18);
        if (p < p118)
        {
            u32 v;
            u32 *end;
            v = 0;
            end = p118;
            do
            {
                *p = v;
                p += 2;
            } while (p < end);
        }
    }
}
