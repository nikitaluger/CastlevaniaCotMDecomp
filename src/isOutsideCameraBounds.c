extern u8 gCameraState[];
extern u8 gMainWorkspace[];
inline int withMargin(s32 arg0)
{
  return arg0 + 0xFFBF0000;
}

/* Returns 1 when (worldX, worldY) lies outside the current camera view
 * rectangle (with fixed margins), 0 when it is inside. */
/**
 * Tests a world position against the current camera view rectangle: it reads the active camera
 * record's X/Y origin and returns 1 when the point lies outside the fixed margins, 0 when it is
 * inside.
 */
s32 isOutsideCameraBounds(s32 worldX, s32 worldY)
{
  u8 *coordTable = gCameraState;
  s32 cameraSlotOffset = (gMainWorkspace[0x18A8] + 1) << 6;
  u8 *cameraXTable = coordTable + 0x1278;
  s32 cameraX = *((s32 *) (cameraXTable + cameraSlotOffset));
  u8 *cameraYTable = coordTable + 0x127C;
  s32 cameraY = *((s32 *) (cameraYTable + cameraSlotOffset));
  s32 xMin = cameraX + 0xFFBF0000;
  s32 xMax = cameraX + 0x01310000;
  s32 yMin = withMargin(cameraY);
  s32 yMax = cameraY + 0x01210000;
  if ((((worldX < xMin) || (worldX > xMax)) || (worldY < yMin)) || (worldY > yMax))
  {
    return 1;
  }
  return 0;
}
