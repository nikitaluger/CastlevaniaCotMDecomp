extern void copyBytes(void *, void *, u32);
extern u16 D_080CEFD4[];

void sub_08037724(void *arg0, void *arg1)
{
    u16 buf[16];
    u8 frame;

    copyBytes(buf, D_080CEFD4, 0x20);
    frame = ++*(u8 *)((u8 *)arg1 + 8);
    *(s16 *)((u8 *)arg0 + 4) = buf[(frame >> 1) & 0xF] + 0x100;
    *(s16 *)((u8 *)arg0 + 6) = buf[((frame >> 1) + 8) & 0xF] + 0x100;
}
