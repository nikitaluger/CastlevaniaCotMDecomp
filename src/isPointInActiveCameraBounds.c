struct S_02025FF0
{
  u8 _0x000[0x18A8];
  u8 cameraIndex;
};
extern struct S_02025FF0 gMainWorkspace;
extern u8 gTilemapPages[];
/* Return 1 when the world point (x,y) lies inside the active camera rectangle,
 * whose half-extents come from the record gTilemapPages[cameraIndex << 6] at +0x10/+0x12.
 * The four 16.16 margins inset each side; 0 when the point is outside. */
/**
 * Returns 1 when the world point (x, y) lies inside the active camera rectangle; the half-extents come
 * from the current camera record's +0x10 and +0x12 fields. The four 16.16 margins inset each side, and
 * 0 is returned when the point falls outside any of them.
 */
s32 isPointInActiveCameraBounds(s32 x, s32 y, u16 xUpperMargin, s32 xLowerMargin, u16 yUpperMargin, u16 yLowerMargin)
{
  u16 xUpper = xUpperMargin;
  u16 yUpper = yUpperMargin;
  u16 yLower = yLowerMargin;
  u8 camIndex = gMainWorkspace.cameraIndex;
  u8 *cameraRecord = gTilemapPages + (camIndex << 6);
  s16 halfWidth = *((s16 *) (cameraRecord + 0x10));
  s16 halfHeight = *((s16 *) (cameraRecord + 0x12));
  s32 xMax = ((s32) halfWidth) << 21;
  s32 yMax = ((s32) halfHeight) << 21;
  s32 xMin = x + (xLowerMargin << 16);
  if (xMin < 0)
  {
    return 0;
  }
  if ((x + (xUpper << 16)) > xMax)
  {
    return 0;
  }
  if ((y + (yLower << 16)) < 0)
  {
    return 0;
  }
  if ((y + (yUpper << 16)) > yMax)
  {
    return 0;
  }
  if (x)
  {
    return 1;
  }
  else
  {
    return 1;
  }
}
