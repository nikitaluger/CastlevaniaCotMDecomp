extern u32 D_02025B80;
void sub_08000F50(void);

void sub_08002BD4(u16 a0)
{
    u8 *p = (u8 *)D_02025B80;

    if (*(u16 *)(p + 2) & 0x8000) return;
    *(u16 *)(p + 2) |= 0x8000;
    *(u16 *)(p + 0x38) = a0;
    *(u16 *)((u8 *)D_02025B80 + 4) = 1;
    sub_08000F50();
}
