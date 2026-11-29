extern u16 gFixedEffectLayerAttrs[];

void sub_08019ED4(void *arg0, void *arg1) {
    u8 *base = *(u8 **)((u8 *)arg0 + 0x3C);
    u16 *attrs = gFixedEffectLayerAttrs;
    u16 v = *(u16 *)((u8 *)arg1 + 0x28);
    u16 *dst;
    switch (v) {
    case 0x2D: attrs += 8; break;
    case 0x2E: attrs += 4; break;
    }
    dst = (u16 *)*(volatile u32 *)(base + 0x28);
    dst[3] = attrs[0];
    dst = (u16 *)*(volatile u32 *)(base + 0x28);
    dst[4] = attrs[1];
    dst = (u16 *)*(volatile u32 *)(base + 0x28);
    dst[5] = attrs[2];
    dst = (u16 *)*(volatile u32 *)(base + 0x28);
    dst[6] = attrs[3];
}
