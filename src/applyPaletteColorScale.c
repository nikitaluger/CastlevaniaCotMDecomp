void applyPaletteColorScale(s32 mask, s32 scale)
{
    u16 *palPtrA;
    u16 *palPtrB;
    u32 maskBit;
    palPtrA = (u16 *) 0x020213E0;
    palPtrB = palPtrA + 0x40;
    maskBit = 1;
    do
    {
        if (maskBit == 0x10)
        {
            do
            {
                palPtrA = (u16 *) 0x020214E0;
            }
            while (0);
            palPtrB = palPtrA + 0x40;
        }
        do
        {
            do
            {
                if (mask & maskBit)
                {
                    u32 i;
                    u32 colorMask;
                    u16 *srcPtr;
                    u16 *dstPtr;
                    i = 0;
                    colorMask = 0x1F;
                    do
                    {
                        srcPtr = palPtrA;
                    }
                    while (0);
                    do
                    {
                        do
                        {
                            do
                            {
                                do
                                {
                                    dstPtr = palPtrB;
                                }
                                while (0);
                            }
                            while (0);
                        }
                        while (0);
                    }
                    while (0);
                    do
                    {
                        u16 color;
                        u32 packed;
                        u32 r;
                        u32 g;
                        u32 bComp;
                        int temp;
                        color = *dstPtr;
                        temp = color & 0x1F;
                        packed = color << 16;
                        r = temp;
                        g = (packed >> 21) & colorMask;
                        bComp = (packed >> 26) & (color = colorMask);
                        r = (r * scale) >> 16;
                        g = (g * scale) >> 16;
                        bComp = (bComp * scale) >> 16;
                        temp = r | (g << 5);
                        do
                        {
                        }
                        while ((unsigned long long) 0);
                        *srcPtr = temp | (r = bComp << 10);
                        srcPtr++;
                        dstPtr++;
                        i++;
                    }
                    while (i <= 0x0F);
                }
            }
            while (0);
        }
        while (0);
        do
        {
            palPtrA = (u16 *) (((u8 *) palPtrA) + 0x20);
        }
        while (0);
        do
        {
            palPtrB = (u16 *) (((u8 *) palPtrB) + 0x20);
        }
        while (0);
        maskBit <<= 1;
    }
    while (maskBit <= 0xFF);
}
