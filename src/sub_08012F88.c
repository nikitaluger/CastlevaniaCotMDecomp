extern u8 gTilemapPages[];
struct MapWorkspace12F88 { u8 pad[0x18A8]; u8 mapIndex; };
extern struct MapWorkspace12F88 gMainWorkspace;
extern s32 getTileTerrain(u8 *, s32, s32);
extern s32 traceTilemapCollision(s32, s32, s32, s32, s32 *, s32 *, s32);
extern s32 getAngleFromDelta(s32, s32);
extern s32 _call_via_r1(s32, s32);

void sub_08012F88(u8 *work, s32 len)
{
  s32 resX;
  s32 resY;
  s32 flagX;
  s32 flagY;
  s32 flagSlope;
  s32 tTop;
  s32 tRight;
  s32 tBot;
  s32 tLeft;
  s32 tBotLeft;
  s32 tBotRight;
  s32 cat;
  s32 angle;
  s32 baseAngle;
  s32 trig;
  s32 *sinFn;

  if (*((s32 *)(work + 16)) == 0 && *((s32 *)(work + 20)) == 0)
    return;
  flagX = 0;
  flagY = 0;
  flagSlope = 0;
  cat = 0;
  traceTilemapCollision(*((s32 *)(work + 8)), *((s32 *)(work + 12)), *((s32 *)(work + 16)), *((s32 *)(work + 20)), &resX, &resY, 14);
  tTop = (u16)getTileTerrain(gTilemapPages + (gMainWorkspace.mapIndex << 6), resX, resY - 0x10000);
  tBot = (u16)getTileTerrain(gTilemapPages + (gMainWorkspace.mapIndex << 6), resX, resY + 0x10000);
  tLeft = (u16)getTileTerrain(gTilemapPages + (gMainWorkspace.mapIndex << 6), resX - 0x10000, resY);
  tRight = (u16)getTileTerrain(gTilemapPages + (gMainWorkspace.mapIndex << 6), resX + 0x10000, resY);
  tBotLeft = (u16)getTileTerrain(gTilemapPages + (gMainWorkspace.mapIndex << 6), resX - 0x10000, resY + 0x10000);
  tBotRight = (u16)getTileTerrain(gTilemapPages + (gMainWorkspace.mapIndex << 6), resX + 0x10000, resY + 0x10000);
  angle = getAngleFromDelta(*((s32 *)(work + 20)), *((s32 *)(work + 16))) & 0xFFFF;
  baseAngle = angle;
  switch (tBot) {
    case 4: case 5: cat = 1; break;
    case 2: cat = 2; break;
    case 6: case 7: cat = 3; break;
    case 3: cat = 4; break;
  }
  switch (tLeft) {
    case 4: case 5: cat = 1; break;
    case 2: cat = 2; break;
    case 6: case 7: cat = 3; break;
    case 3: cat = 4; break;
  }
  switch (tRight) {
    case 4: case 5: cat = 1; break;
    case 2: cat = 2; break;
    case 6: case 7: cat = 3; break;
    case 3: cat = 4; break;
  }
  switch (tBotLeft) {
    case 4: case 5: cat = 1; break;
    case 2: cat = 2; break;
    case 6: case 7: cat = 3; break;
    case 3: cat = 4; break;
  }
  switch (tBotRight) {
    case 4: case 5: cat = 1; break;
    case 2: cat = 2; break;
    case 6: case 7: cat = 3; break;
    case 3: cat = 4; break;
  }
  if (*((s32 *)(work + 16)) < 0) {
    if (tLeft == 1 || tLeft == 12)
      flagX = 1;
  } else if (*((s32 *)(work + 16)) > 0) {
    if (tRight == 1 || tRight == 12)
      flagX = 1;
  }
  if (*((s32 *)(work + 20)) < 0) {
    if (tTop == 1 || tTop == 12)
      flagY = 1;
  }
  if (*((s32 *)(work + 20)) > 0) {
    switch (tBot) {
      case 1: case 8: case 12: case 16: case 17: flagSlope = 1; break;
      default: break;
    }
  }
  switch (cat) {
    case 1:
      if ((u32)(baseAngle - 0x7000) > 0x8000)
        angle = (0x1E000 - baseAngle) & 0xFFFF;
      break;
    case 2:
      if ((u32)(baseAngle - 0x6000) > 0x8000)
        angle = (0x1C000 - baseAngle) & 0xFFFF;
      break;
    case 3:
      if ((u32)(baseAngle - 0x1001) <= 0x7FFE)
        angle = (0x12000 - baseAngle) & 0xFFFF;
      break;
    case 4:
      if ((u32)(baseAngle - 0x2001) <= 0x7FFE)
        angle = (0x14000 - baseAngle) & 0xFFFF;
      break;
    default:
      if (flagSlope == 1)
        angle = (-baseAngle) & 0xFFFF;
      break;
  }
  if (flagY == 1)
    angle = (-baseAngle) & 0xFFFF;
  if (flagX == 1)
    angle = (0x8000 - baseAngle) & 0xFFFF;
  sinFn = (s32 *)0x08671BFC;
  *((s32 *)(work + 16)) = (s32)(((s64)len * _call_via_r1(angle + 0x4000, *sinFn)) / 65536);
  *((s32 *)(work + 20)) = (s32)(((s64)len * _call_via_r1(angle, *sinFn)) / 65536);
}
