extern void computeRotatedChildOffset(u8 *entity, s32 angle, s32 *outX, s32 *outY);
extern s32 fixedPointDistance(s32 arg0, s32 arg1);
extern s32 getAngleFromDelta(s32 arg0, s32 arg1);
extern s32 sub_080C31E0(s32 arg0, s32 arg1);
extern void sub_080C31E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void *sub_08026C7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gTrigFuncTable;
extern s32 gMenuScriptCallback;
/**
 * Step handler for a scripted moving entity. It steers the work position toward a rotated child offset
 * (snapping when the target is within range, otherwise moving by an angle-derived delta), then once
 * the per-step delay passes it spawns a child object at that position and advances the script.
 */
void steerAndSpawnChild(u8 *actor)
{
  s32 targetOffset[2];
  u8 *workState;
  u32 flagsOffset;
  s32 zeroValue;
  u8 *stepState;
  s32 dx;
  unsigned long dxCopy;
  s32 dy;
  s32 angle;
  u8 *callback;
  s32 *trigTable;
  short spriteFlagsCopy;
  s32 zero;
  int spriteFlags;
  workState = *((u8 **) (actor + 0x3C));
  stepState = workState + 0x48;
  computeRotatedChildOffset(actor, *((s32 *) (stepState + 8)), &targetOffset[0], &targetOffset[1]);
  dx = targetOffset[0] - (*((s32 *) (workState + 8)));
  dy = targetOffset[1] - (*((s32 *) (workState + 12)));
  if (fixedPointDistance(dx, dy) <= 0x3FFFF)
  {
    *((s32 *) (workState + 8)) = targetOffset[0];
    *((s32 *) (workState + 12)) = targetOffset[1];
  }
  else
  {
    dxCopy = dx;
    angle = getAngleFromDelta(dy, dxCopy);
    trigTable = &gTrigFuncTable;
    *((s32 *) (workState + 8)) = (sub_080C31E0(angle + 0x4000, *trigTable) << 2) + (*((s32 *) (workState + 8)));
    *((s32 *) (workState + 12)) = (sub_080C31E0(angle, *trigTable) << 2) + (*((s32 *) (workState + 12)));
  }
  do
  {
    if ((*((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19))) > 10)
    {
      flagsOffset = 0x64;
 do { } while (0);
      spriteFlags = (*((u16 *) (actor + flagsOffset))) | 0x20;
      zero = 0;
      dx = spriteFlags;
      spriteFlagsCopy = dx;
      callback = *((u8 **) (actor + 0x30));
      *((u16 *) (actor + 0x64)) = spriteFlagsCopy;
      sub_08026C7C(*((s32 *) (workState + 8)), *((s32 *) (workState + 12)), *((s16 *) (stepState + 0x18)), *((s16 *) (stepState + 0x22)), *((s16 *) (workState + 0x1C)));
      callback = *((u8 **) (actor + 0x30));
      if (callback != 0)
      {
        sub_080C31E0((s32) callback, *((s32 *) (callback + 0x24)));
      }
      zeroValue = zero;
      *((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x17)) = zeroValue;
      {
        s32 *slot = &gMenuScriptCallback;
        sub_080C31E8((s32) (actor + 0x18), (s32) (actor + 0x22), 1, *slot);
        do
        {
        }
        while (0);
        if (1)
        {
        }
      }
    }
  }
  while (0);
}
