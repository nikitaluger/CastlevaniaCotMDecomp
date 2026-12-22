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
/**
 * Updates an actor each frame: if its world position is outside the camera bounds, switches the actor
 * to its off-screen state handler; otherwise steps its animation, advances motion with gravity, and
 * converts world position to sprite screen coordinates using the current camera table.
 */
void updateActorWithCameraCulling(void *actor)
{
  void *self = actor;
  void *sprite;
  void *actorData;
  u8 *animTrack;
  u8 *cameraTable;
  u32 cameraOffset;
  u8 *camXBase;
  u8 *camYBase;

  sprite = *((void **) (((u8 *) self) + 0x38));
  actorData = *((void **) (((u8 *) self) + 0x3C));
  animTrack = ((u8 *) actorData) + 0x34;
  if (isOutsideCameraBounds(*((s32 *) (((u8 *) actorData) + 0x08)), *((s32 *) (((u8 *) actorData) + 0x0C))) == 1)
  {
    sub_080C31E0(self, *((void **) (((u8 *) self) + 0x24)));
    return;
  }
  stepAnimationTrack(sprite, animTrack);
  advanceMotion(actorData, 0x16C1);
  cameraTable = gCameraState;
  cameraOffset = (gMainWorkspace.cameraIndex + 1) * 0x40;
  camXBase = cameraTable + 0x1278;
  *((s32 *) (((u8 *) sprite) + 0x14)) = (*((s32 *) (((u8 *) actorData) + 0x08))) - ((*((s32 *) (camXBase + cameraOffset)) + 0x8000) & 0xFFFF0000);
  cameraOffset = (gMainWorkspace.cameraIndex + 1) * 0x40;
  camYBase = cameraTable + 0x127C;
  *((s32 *) (((u8 *) sprite) + 0x18)) = (*((s32 *) (((u8 *) actorData) + 0x0C))) - ((*((s32 *) (camYBase + cameraOffset)) + 0xFFFF8000) & 0xFFFF0000);
}
