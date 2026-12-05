s32 stepAnimationTrack(void *, void *);
s32 advanceMotion(void *, s32);
s32 isOutsideCameraBounds(s32, s32);
s32 sub_080C31E0(void *, void *);
struct S_02025FF0_18A8 { u8 _0x000[0x18A8]; u8 cameraIndex; };
extern struct S_02025FF0_18A8 gMainWorkspace;
extern u8 gCameraState[];

/* Actor update: switch state when out of view, otherwise advance the
 * animation, apply gravity, and recompute screen coordinates from the
 * camera table. */
/* Actor update: switch state when out of view, otherwise advance the animation, apply gravity, and recompute screen coordinates from the camera table. */ void updateProjectileSpriteWithGravity(void *arg0)
{
  void *self = arg0;
  void *sprite;
  void *work;
  u8 *animState;
  u8 *coordTable;
  u32 coordOffset;
  u8 *xBase;
  u8 *yBase;

  sprite = *((void **) (((u8 *) self) + 0x38));
  work = *((void **) (((u8 *) self) + 0x3C));
  animState = ((u8 *) work) + 0x34;
  if (isOutsideCameraBounds(*((s32 *) (((u8 *) work) + 0x08)), *((s32 *) (((u8 *) work) + 0x0C))) == 1)
  {
    sub_080C31E0(self, *((void **) (((u8 *) self) + 0x24)));
    return;
  }
  stepAnimationTrack(sprite, animState);
  advanceMotion(work, 0x16C1);
  coordTable = gCameraState;
  coordOffset = (gMainWorkspace.cameraIndex + 1) * 0x40;
  xBase = coordTable + 0x1278;
  *((s32 *) (((u8 *) sprite) + 0x14)) = (*((s32 *) (((u8 *) work) + 0x08))) - ((*((s32 *) (xBase + coordOffset)) + 0x8000) & 0xFFFF0000);
  coordOffset = (gMainWorkspace.cameraIndex + 1) * 0x40;
  yBase = coordTable + 0x127C;
  *((s32 *) (((u8 *) sprite) + 0x18)) = (*((s32 *) (((u8 *) work) + 0x0C))) - ((*((s32 *) (yBase + coordOffset)) + 0xFFFF8000) & 0xFFFF0000);
}
