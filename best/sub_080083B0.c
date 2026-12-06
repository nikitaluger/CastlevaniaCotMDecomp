extern s32 sub_08000E98(s32, void *, void *, s32, s32);
extern s32 sub_080C2F20(s32, s32);
extern void sub_080C31E4(void *, void *, s32);

void sub_080083B0(void *entity)
{
    void *gfxState;
    volatile u32 *dmaReg;
    u32 paletteAddr;
    u16 *palette;
    u16 *color;
    u32 colorMask;
    u32 maxColor;
    u32 row;
    u32 col;
    u32 nextRow;
    u32 rowOffset;
    u32 red;
    u32 green;
    u32 blue;
    u32 shifted;
    u32 invRed;
    u32 invGreen;
    u32 invBlue;
    u32 productRed;
    u32 productGreen;
    u32 productBlue;
    u8 fade;
    u32 slotOffset;
    u8 *cmdSlot;
    s32 *scriptStepPtr;

    gfxState = *(void **)((u8 *)entity + 0x3C);
    dmaReg = (volatile u32 *)0x040000D4;
    dmaReg[0] = 0x08645884;
    paletteAddr = (u32)gfxState + 0x1C;
    dmaReg[1] = paletteAddr;
    dmaReg[2] = 0x80000030;
    (void)dmaReg[2];
    row = 0;
    maxColor = 0x1F;
    colorMask = 0x1F;
    palette = (u16 *)paletteAddr;
    do {
        col = 0;
        rowOffset = row * 32;
        nextRow = ++row;
        color = (u16 *)(rowOffset + (u32)palette);
        do {
            u16 color16 = *color;
            red = color16 & 0x1F;
            shifted = (u32)color16 << 16;
            green = (shifted >> 21) & colorMask;
            blue = (shifted >> 26) & colorMask;
            invRed = maxColor - red;
            fade = *(u8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22)) * 2 + 0x19);
            productRed = invRed * fade;
            red = red + sub_080C2F20(productRed, 0xC0);
            invGreen = maxColor - green;
            fade = *(u8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22)) * 2 + 0x19);
            productGreen = invGreen * fade;
            green = green + sub_080C2F20(productGreen, 0xC0);
            invBlue = maxColor - blue;
            fade = *(u8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22)) * 2 + 0x19);
            productBlue = invBlue * fade;
            blue = blue + sub_080C2F20(productBlue, 0xC0);
            red &= colorMask;
            green &= colorMask;
            green <<= 5;
            red |= green;
            blue &= colorMask;
            blue <<= 10;
            red |= blue;
            *color = (u16)red;
            color++;
            col++;
        } while (col <= 0x0F);
        row = nextRow;
    } while (row <= 2);
    sub_08000E98(1, palette, (void *)(0xA0 << 0x13), 0x60, 0x10);
    slotOffset = (*(s16 *)((u8 *)entity + 0x22)) * 2;
    cmdSlot = (u8 *)(slotOffset + (u32)entity);
    if (cmdSlot[0x19] == 0xC0) {
        cmdSlot[0x19] = 0;
        scriptStepPtr = (s32 *)0x08671BB0;
        sub_080C31E4((u8 *)entity + 0x18, (u8 *)entity + 0x22, *scriptStepPtr);
    }
}
