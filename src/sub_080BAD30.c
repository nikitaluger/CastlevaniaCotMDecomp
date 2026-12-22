extern u32 depthBandWorldX[];
extern u32 depthBandWorldY[];
void setFacingDirection(void *subject, u32 worldX);
u32 playerDepthBandX(void);
u32 playerDepthBandY(void);

void sub_080BAD30(void *arg0) {
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    u8 *layer = work + 0x48;
    u8 *subject = *(u8 **)((u8 *)arg0 + 0x4C);
    u32 snappedX;

    *(u32 *)(layer + 0x5C) = playerDepthBandX();
    *(u32 *)(layer + 0x60) = playerDepthBandY();

    snappedX = depthBandWorldX[*(u32 *)(layer + 0x5C)];
    *(u32 *)(work + 0x08) = snappedX;
    *(u32 *)(work + 0x0C) = depthBandWorldY[*(u32 *)(layer + 0x60)];

    setFacingDirection(subject, snappedX);
}
