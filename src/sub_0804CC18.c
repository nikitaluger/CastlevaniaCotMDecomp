extern u16 D_080CF9A8[];

void sub_0804CC18(u8 *arg0, u8 *arg1)
{
    u8 *inner = *(u8 **)(arg0 + 0x3C);
    u16 *tbl = D_080CF9A8;
    u16 kind = *(u16 *)(arg1 + 0x28);

    switch (kind) {
    case 0x15:
    case 0x16:
    case 0x1B:
        *(u8 *)(*(volatile u32 *)(inner + 0x28) + 1) = 0;
        break;
    }
    *(u16 *)(*(volatile u32 *)(inner + 0x28) + 6) = tbl[0];
    *(u16 *)(*(volatile u32 *)(inner + 0x28) + 8) = tbl[1];
    *(u16 *)(*(volatile u32 *)(inner + 0x28) + 0xA) = tbl[2];
    *(u16 *)(*(volatile u32 *)(inner + 0x28) + 0xC) = tbl[3];
}
