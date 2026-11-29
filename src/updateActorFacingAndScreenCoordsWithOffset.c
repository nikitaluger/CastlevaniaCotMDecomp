extern void setSpriteFlipForDirection(void *a, s32 b);
extern void forceAnimationFrame(void *a, void *b, s32 c, s32 d);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Updates an actor's facing and direction-displaced world position from its
 * state byte, then converts that position into camera-relative screen coords. */
void updateActorFacingAndScreenCoordsWithOffset(void *arg0) {
    u8 *self = (u8 *)arg0;
    void *parent = *(void **)(self + 0x38);
    u8 *component = (u8 *)*(void **)(self + 0x3C);
    u8 *gfxDesc = component + 0x34;
    u16 flipFlags;
    s8 state;

    *(u32 *)(component + 0x10) = *(u32 *)(self + 0x6C);

    if ((s8)self[0x7C] == 1) {
      u16 flipFlags_1;
        *(s32 *)(component + 0x08) = *(s32 *)(self + 0x4C) - (*(s32 *)(self + 0x6C) << 21);
        *(s32 *)(component + 0x0C) = *(s32 *)(self + 0x5C) + (s32)0xFFE00000;
        flipFlags_1 = 0x800;
      *(u16 *)((u8 *)parent + 0x08) = flipFlags_1;
    } else {
      u16 flipFlags_2;
        s32 dir = *(s32 *)(self + 0x6C);
        *(s32 *)(component + 0x08) = *(s32 *)(self + 0x4C) - (((dir << 3) - dir) << 18);
        *(s32 *)(component + 0x0C) = *(s32 *)(self + 0x5C) + (s32)0xFFDC0000;
        flipFlags_2 = 0xFC00;
      *(u16 *)((u8 *)parent + 0x08) = flipFlags_2;
    }
    

    setSpriteFlipForDirection(parent, *(s32 *)(component + 0x10));

    if ((s8)self[0x7C] != (s8)self[0x80]) {
        self[0x80] = self[0x7C];
        state = (s8)self[0x7C];
        if (state == 0) {
            *(u8 *)((u8 *)parent + 0x2A) &= 0xBF;
            goto COORD;
        }
        if (state < 0) goto COORD;
        if (state > 2) goto COORD;
        *(u8 *)((u8 *)parent + 0x2A) |= 0x40;
        forceAnimationFrame(parent, gfxDesc, 0x24, 0);
    }

COORD:
    {
        u8 *camera = gCameraState;
        u8 *workspace = gMainWorkspace;
        u8 *camX;
        u8 *camY;
        u32 camOffset;

        workspace += 0x18A8;

        camOffset = ((u32)*workspace + 1) * 0x40;
        camX = camera + 0x1278;
        *(u32 *)((u8 *)parent + 0x14) = *(u32 *)((u8 *)component + 0x08) - ((*(u32 *)(camX + camOffset) + 0x8000) & 0xFFFF0000);

        camOffset = ((u32)*workspace + 1) * 0x40;
        camY = camera + 0x127C;
        *(u32 *)((u8 *)parent + 0x18) = *(u32 *)((u8 *)component + 0x0C) - ((*(u32 *)(camY + camOffset) + 0xFFFF8000) & 0xFFFF0000);
    }
}
