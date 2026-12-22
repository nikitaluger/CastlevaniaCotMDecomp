extern u8 gCameraState[];
extern u8 gMainWorkspace[];

static inline u16 get_8000(void)
{
    return 0x8000;
}

struct Rec {
    s32 f0;
    s32 f4;
    u8 _pad[0x38];
};

struct Base {
    u8 _pad[0x1278];
    struct Rec rec[2];
    u8 _pad2[0x1C];
    u16 x, y, z;
};

/* Convert a world position to camera-relative coordinates: look up the active camera
 * origin in the coordinate table using the global camera index, round it to whole
 * pixels, subtract it from (worldX, worldY), and store the result plus angle+0x8000
 * into the global state at 0x1314/0x1316/0x1318. */
/**
 * Convert a world position to camera-relative coordinates using the active camera origin, and store
 * the result plus angle+0x8000 into the camera state.
 */
void worldToCameraCoords(s32 worldX, s32 worldY, u16 angle)
{
    struct Base *camera = (struct Base *)gCameraState;
    u8 *gameState = gMainWorkspace;
    u8 cameraIndex;
    s32 originX, originY;
    u16 halfPixel;
    s32 angleOffset;
    u16 angleValue;

    gameState += 0x18A8;

    cameraIndex = *gameState;
    originX = camera->rec[cameraIndex + 1].f0;
    halfPixel = get_8000();
    camera->x = (u32)(worldX - ((originX + halfPixel) & 0xFFFF0000)) >> 16;

    cameraIndex = *gameState;
    originY = camera->rec[cameraIndex + 1].f4;
    camera->y = (u32)(worldY - ((originY + (s32)0xFFFF8000) & 0xFFFF0000)) >> 16;

    angleValue = angle + halfPixel;
    angleOffset = 0x1318;
    *(u16 *)((u8 *)camera + angleOffset) = angleValue;
}
