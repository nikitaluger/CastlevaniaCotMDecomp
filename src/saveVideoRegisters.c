typedef struct {
    u16 dispcnt;
    u16 bldy;
    u16 bg0cnt;
    u16 bg1cnt;
    u16 bg2cnt;
    u16 win0h;
    u16 win1h;
    u16 win0v;
    u16 win1v;
    u16 winin;
    u16 winout;
    u16 bg0hofs;
    u16 bg0vofs;
    u16 bg1hofs;
    u16 bg1vofs;
    u16 bg2hofs;
    u16 bg2vofs;
    u16 bg3hofs;
    u16 bg3vofs;
    u16 bg0pa;
    u16 bg0pb;
    u16 bg0pc;
    u16 bg0pd;
    u16 bg1pa;
    u16 bg1pb;
    u16 bg1pc;
    u16 bg1pd;
    u16 bg2pa;
    u16 bg2pb;
    u16 bg2pc;
    u16 bg2pd;
    u16 bg3pa;
    u16 bg3pb;
    u16 bg3pc;
    u16 bg3pd;
    u16 mosaic;
    u16 io3A;
    u16 io3C;
    u16 io3E;
} VideoRegisterSave;

/**
 * Snapshots every display and background register (DISPCNT, blend, BG
 * control, windows, scroll offsets, affine parameters and mosaic) into the
 * IWRAM save area at 0x03000830 so the video hardware can be reconfigured and
 * restored afterwards.
 */
void saveVideoRegisters(void)
{
    VideoRegisterSave *save;

    save = (VideoRegisterSave *)0x03000830;
    save->dispcnt = *(u16 *)0x04000000;
    save->bldy = *(u16 *)0x0400004C;
    save->bg0cnt = *(u16 *)0x04000050;
    save->bg1cnt = *(u16 *)0x04000052;
    save->bg2cnt = *(u16 *)0x04000054;
    save->win0h = *(u16 *)0x04000040;
    save->win1h = *(u16 *)0x04000042;
    save->win0v = *(u16 *)0x04000044;
    save->win1v = *(u16 *)0x04000046;
    save->winin = *(u16 *)0x04000048;
    save->winout = *(u16 *)0x0400004A;
    save->bg0hofs = *(u16 *)0x04000008;
    save->bg0vofs = *(u16 *)0x0400000A;
    save->bg1hofs = *(u16 *)0x0400000C;
    save->bg1vofs = *(u16 *)0x0400000E;
    save->bg2hofs = *(u16 *)0x04000010;
    save->bg2vofs = *(u16 *)0x04000012;
    save->bg3hofs = *(u16 *)0x04000014;
    save->bg3vofs = *(u16 *)0x04000016;
    save->bg0pa = *(u16 *)0x04000018;
    save->bg0pb = *(u16 *)0x0400001A;
    save->bg0pc = *(u16 *)0x0400001C;
    save->bg0pd = *(u16 *)0x0400001E;
    save->bg1pa = *(u16 *)0x04000020;
    save->bg1pb = *(u16 *)0x04000022;
    save->bg1pc = *(u16 *)0x04000024;
    save->bg1pd = *(u16 *)0x04000026;
    save->bg2pa = *(u16 *)0x04000028;
    save->bg2pb = *(u16 *)0x0400002A;
    save->bg2pc = *(u16 *)0x0400002C;
    save->bg2pd = *(u16 *)0x0400002E;
    save->bg3pa = *(u16 *)0x04000030;
    save->bg3pb = *(u16 *)0x04000032;
    save->bg3pc = *(u16 *)0x04000034;
    save->bg3pd = *(u16 *)0x04000036;
    save->mosaic = *(u16 *)0x04000038;
    save->io3A = *(u16 *)0x0400003A;
    save->io3C = *(u16 *)0x0400003C;
    save->io3E = *(u16 *)0x0400003E;
}
