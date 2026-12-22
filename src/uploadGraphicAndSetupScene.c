extern void startMessageScene(u8, u8);

struct CameraState {
    u8 _0[0x1262];
    u16 gfxFlags;
    u8 _1[0x1443 - 0x1264];
    u8 gfxIndex;
};
extern struct CameraState gCameraState;

struct MessageBanner {
    u8 _0[0xD8];
    u16 stateFlag;
    u8 counter;
    u8 gfxIndex;
    u8 kind;
    u8 index;
};
extern struct MessageBanner gMessageBanner;

extern volatile u32 D_040000D4[];

/**
 * Uploads the graphic at 0x08442570 into VRAM with a DMA3 copy whose
 * destination is offset by the camera's graphics flags, then sets up the
 * message-window scene for the given kind/index and records that scene in the
 * message banner state.
 */
void uploadGraphicAndSetupScene(u8 kind, u8 index) {
    struct CameraState *p;
    D_040000D4[0] = 0x08442570;
    p = &gCameraState;
    D_040000D4[1] = 0x06000440 + ((p->gfxFlags & 0x1F00) << 3);
    D_040000D4[2] = 0x80000060;
    (void)D_040000D4[2];
    startMessageScene(kind, index);
    gMessageBanner.counter = 0;
    gMessageBanner.kind = kind;
    gMessageBanner.index = index;
    gMessageBanner.stateFlag = 0xF0;
    gMessageBanner.gfxIndex = p->gfxIndex;
}
