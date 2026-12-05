void updateProjectileOffset(void *arg0, void *arg1) {
    u8 *a0 = (u8 *)arg0;
    u8 *a1 = (u8 *)arg1;
    u32 c = *(u32 *)(a1 + 0x68) + 1;
    *(u32 *)(a1 + 0x68) = c;
    if ((c & 0xF) == 0) {
        switch (c & 0x30) {
        case 0:
        case 0x10:
            *(s32 *)(a0 + 0x0C) -= 0x10000;
            break;
        case 0x20:
        case 0x30:
            *(s32 *)(a0 + 0x0C) += 0x10000;
            break;
        }
    }
}
