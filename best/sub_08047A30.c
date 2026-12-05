
extern u16 D_080CF8B0[];

void sub_08047A30(void *arg0, void *arg1) {
    void *r3 = arg1;
    u16 *p = D_080CF8B0;
    u16 v = *(u16 *)((u8 *)arg0 + 0x28);
    u16 *dst;
    switch (v) {
    case 0x23: p += 4; break;
    case 0x2A: p += 8; break;
    }
    dst = (u16 *)*(volatile u32 *)((u8 *)r3 + 0x28);
    dst[3] = p[0];
    dst = (u16 *)*(volatile u32 *)((u8 *)r3 + 0x28);
    dst[4] = p[1];
    dst = (u16 *)*(volatile u32 *)((u8 *)r3 + 0x28);
    dst[5] = p[2];
    dst = (u16 *)*(volatile u32 *)((u8 *)r3 + 0x28);
    dst[6] = p[3];
}
