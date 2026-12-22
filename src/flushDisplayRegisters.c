/* Shadow copy of the GBA LCD registers at 0x03000830, in the order they are
 * flushed to hardware. */
typedef struct DisplayShadow {
    u16 dispCnt;    /* 0x04000000 */
    u16 mosaic;     /* 0x0400004C */
    u16 blendCnt;   /* 0x04000050 */
    u16 blendAlpha; /* 0x04000052 */
    u16 blendY;     /* 0x04000054 */
    u16 win0H;      /* 0x04000040 */
    u16 win1H;      /* 0x04000042 */
    u16 win0V;      /* 0x04000044 */
    u16 win1V;      /* 0x04000046 */
    u16 winIn;      /* 0x04000048 */
    u16 winOut;     /* 0x0400004A */
    u16 bg0Cnt;     /* 0x04000008 */
    u16 bg1Cnt;     /* 0x0400000A */
    u16 bg2Cnt;     /* 0x0400000C */
    u16 bg3Cnt;     /* 0x0400000E */
    u16 bg0Hofs;    /* 0x04000010 */
    u16 bg0Vofs;    /* 0x04000012 */
    u16 bg1Hofs;    /* 0x04000014 */
    u16 bg1Vofs;    /* 0x04000016 */
    u16 bg2Hofs;    /* 0x04000018 */
    u16 bg2Vofs;    /* 0x0400001A */
    u16 bg3Hofs;    /* 0x0400001C */
    u16 bg3Vofs;    /* 0x0400001E */
    u16 bg2Pa;      /* 0x04000020 */
    u16 bg2Pb;      /* 0x04000022 */
    u16 bg2Pc;      /* 0x04000024 */
    u16 bg2Pd;      /* 0x04000026 */
    u16 bg2XLo;     /* 0x04000028 */
    u16 bg2XHi;     /* 0x0400002A */
    u16 bg2YLo;     /* 0x0400002C */
    u16 bg2YHi;     /* 0x0400002E */
    u16 bg3Pa;      /* 0x04000030 */
    u16 bg3Pb;      /* 0x04000032 */
    u16 bg3Pc;      /* 0x04000034 */
    u16 bg3Pd;      /* 0x04000036 */
    u16 bg3XLo;     /* 0x04000038 */
    u16 bg3XHi;     /* 0x0400003A */
    u16 bg3YLo;     /* 0x0400003C */
    u16 bg3YHi;     /* 0x0400003E */
} DisplayShadow;

/*
 * Flushes the display-register shadow block to the GBA LCD registers: display
 * control, mosaic, blending, window and BG control/scroll/affine registers.
 */
void flushDisplayRegisters(void)
{
    vu16 *dispCntReg = (vu16 *)0x04000000;
    DisplayShadow *shadow = (DisplayShadow *)0x03000830;

    *dispCntReg = shadow->dispCnt;
    *(volatile u16 *)0x0400004C = shadow->mosaic;
    *(volatile u16 *)0x04000050 = shadow->blendCnt;
    *(volatile u16 *)0x04000052 = shadow->blendAlpha;
    *(volatile u16 *)0x04000054 = shadow->blendY;
    *(volatile u16 *)0x04000040 = shadow->win0H;
    *(volatile u16 *)0x04000042 = shadow->win1H;
    *(volatile u16 *)0x04000044 = shadow->win0V;
    *(volatile u16 *)0x04000046 = shadow->win1V;
    *(volatile u16 *)0x04000048 = shadow->winIn;
    *(volatile u16 *)0x0400004A = shadow->winOut;
    *(volatile u16 *)0x04000008 = shadow->bg0Cnt;
    *(volatile u16 *)0x0400000A = shadow->bg1Cnt;
    *(volatile u16 *)0x0400000C = shadow->bg2Cnt;
    *(volatile u16 *)0x0400000E = shadow->bg3Cnt;
    *(volatile u16 *)0x04000010 = shadow->bg0Hofs;
    *(volatile u16 *)0x04000012 = shadow->bg0Vofs;
    *(volatile u16 *)0x04000014 = shadow->bg1Hofs;
    *(volatile u16 *)0x04000016 = shadow->bg1Vofs;
    *(volatile u16 *)0x04000018 = shadow->bg2Hofs;
    *(volatile u16 *)0x0400001A = shadow->bg2Vofs;
    *(volatile u16 *)0x0400001C = shadow->bg3Hofs;
    *(volatile u16 *)0x0400001E = shadow->bg3Vofs;
    *(volatile u16 *)0x04000020 = shadow->bg2Pa;
    *(volatile u16 *)0x04000022 = shadow->bg2Pb;
    *(volatile u16 *)0x04000024 = shadow->bg2Pc;
    *(volatile u16 *)0x04000026 = shadow->bg2Pd;
    *(volatile u16 *)0x04000028 = shadow->bg2XLo;
    *(volatile u16 *)0x0400002A = shadow->bg2XHi;
    *(volatile u16 *)0x0400002C = shadow->bg2YLo;
    *(volatile u16 *)0x0400002E = shadow->bg2YHi;
    *(volatile u16 *)0x04000030 = shadow->bg3Pa;
    *(volatile u16 *)0x04000032 = shadow->bg3Pb;
    *(volatile u16 *)0x04000034 = shadow->bg3Pc;
    *(volatile u16 *)0x04000036 = shadow->bg3Pd;
    *(volatile u16 *)0x04000038 = shadow->bg3XLo;
    *(volatile u16 *)0x0400003A = shadow->bg3XHi;
    *(volatile u16 *)0x0400003C = shadow->bg3YLo;
    *(volatile u16 *)0x0400003E = shadow->bg3YHi;
}
