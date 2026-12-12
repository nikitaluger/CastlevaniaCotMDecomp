extern u8 D_020227EC[];

void sub_080065D4(s32 start, s32 end, u32 col, u16 value)
{
    s32 i;
    u32 colOff;
    u32 temp;

    if (start > end)
        return;
    do { temp = col << 5; } while (0);
    i = start;
    if (i <= end) {
        colOff = temp;
        do {
            *(u16 *)((D_020227EC + i * 72) + 0x00 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x02 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x04 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x06 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x08 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x0a + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x0c + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x0e + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x10 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x12 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x14 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x16 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x18 + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x1a + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x1c + colOff) = value;
            *(u16 *)((D_020227EC + i * 72) + 0x1e + colOff) = value;
            i++;
        } while (i <= end);
    }
}
