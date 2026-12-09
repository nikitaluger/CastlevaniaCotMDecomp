extern u8 gCameraState[];
extern u8 gMainWorkspace[];

s32 sub_080985D0(s32 worldX, s32 worldY)
{
  u8 *coordTable = gCameraState;
  s32 recordOffset = (gMainWorkspace[0x18A8] + 1) << 6;
  u8 *xBase = coordTable + 0x1278;
  s32 originX = *((s32 *) (xBase + recordOffset));
  u8 *yBase = coordTable + 0x127C;
  s32 originY = *((s32 *) (yBase + recordOffset));
  s32 xMin = originX + 0x00008000;
  s32 xMax = originX + 0x00F08000;
  s32 yMin = originY + 0xFFFF8000;
  s32 yMax = originY + 0x009F8000;
  if ((((worldX < xMin) || (worldX > xMax)) || (worldY < yMin)) || (worldY > yMax))
  {
    return 0;
  }
  return 1;
}
