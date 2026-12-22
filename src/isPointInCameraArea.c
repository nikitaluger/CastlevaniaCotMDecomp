extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/**
 * Returns 1 when a 16.16 fixed-point world point lies inside the current area record's camera view (a
 * 240x160 pixel rectangle with a half-pixel margin), 0 otherwise.
 */
s32 isPointInCameraArea(s32 worldX, s32 worldY)
{
  u8 *cameraTable = gCameraState;
  s32 areaRecordOffset = (gMainWorkspace[0x18A8] + 1) << 6;
  u8 *areaXAddr = cameraTable + 0x1278;
  s32 areaOriginX = *((s32 *) (areaXAddr + areaRecordOffset));
  s32 areaXMin = areaOriginX + 0x00008000;
  s32 areaXMax = areaOriginX + 0x00F08000;
  u8 *areaYAddr = cameraTable + 0x127C;
  s32 areaOriginY = *((s32 *) (areaYAddr + areaRecordOffset));
  s32 areaYMin = areaOriginY + 0xFFFF8000;
  s32 areaYMax = areaOriginY + 0x009F8000;
  __repair_rows: { if ((((worldX < areaXMin) || (worldX > areaXMax)) || (worldY < areaYMin))) {
    return 0;
  } else if ((worldY > areaYMax)) {
    return 0;
  } }
if (0) goto __repair_rows;
  return 1;
}
