s32 scaleByRandom(s32);
void spawnEffectAtPosition(s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Spawn effect 0x1AA at a random point inside the visible area: X in
 * [0x108000, 0x108000+0xD00000] and Y in [0xF8000, 0xF8000+0x180000] above
 * the current camera origin. */
/**
 * Spawns effect 0x1AA at a random point inside the visible camera area. X and Y are each a random
 * fraction of the screen extent added to the current camera origin, which is read from the camera
 * position table indexed by the camera slot in the main workspace.
 */
void spawnRandomOnScreenEffect(void) {
    u8 *cameraState;
    u8 *pCameraIndex;
    u8 *pCameraX;
    u8 *pCameraY;
    u32 cameraOffset;
    s32 spawnX;
    s32 spawnY;

    cameraState = gCameraState;
    pCameraIndex = gMainWorkspace;
    pCameraIndex += 0x18A8;
    pCameraX = cameraState + 0x1278;
    spawnX = scaleByRandom(0xD00000);
    spawnX += 0x108000;
    cameraOffset = ((u32)*pCameraIndex + 1) * 0x40;
    spawnX += *(s32 *)(cameraOffset + (u32)pCameraX);
    pCameraY = cameraState + 0x127C;
    spawnY = scaleByRandom(0x180000);
    spawnY += 0xF8000;
    cameraOffset = ((u32)*pCameraIndex + 1) * 0x40;
    spawnY += *(s32 *)(cameraOffset + (u32)pCameraY);
    spawnEffectAtPosition(spawnX, spawnY);
}
