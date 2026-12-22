s32 advanceMotion(void *, s32);
s32 isOutsideCameraBounds(s32, s32);
s32 sub_080C31E0(void *, void *);

struct S_02025FF0_18A8 { u8 _0x000[0x18A8]; u8 cameraIndex; };
extern struct S_02025FF0_18A8 gMainWorkspace;
extern u8 gCameraState[];

/* Actor update: switch state when out of view, otherwise integrate motion and
 * recompute the sprite's screen coordinates from the camera table. */
/**
 * Advances an actor's motion and updates its sprite screen position relative to the camera, or
 * dispatches its next state when outside camera bounds.
 */
void updateActorMotionAndScreenPos(void *actor)
{
  void *actorSelf = actor;
  void *sprite;
  void *body;
  u8 *cameraTable;
  u32 cameraOffset;
  u8 *cameraXBase;
  u8 *cameraYBase;

  sprite = *((void **) (((u8 *) actorSelf) + 0x38));
  body = *((void **) (((u8 *) actorSelf) + 0x3C));

  if (isOutsideCameraBounds(*((s32 *) (((u8 *) body) + 0x08)), *((s32 *) (((u8 *) body) + 0x0C))) == 1)
  {
    sub_080C31E0(actorSelf, *((void **) (((u8 *) actorSelf) + 0x24)));
    return;
  }

  advanceMotion(body, 0x16C1);

  cameraTable = gCameraState;
  cameraOffset = (gMainWorkspace.cameraIndex + 1) * 0x40;
  cameraXBase = cameraTable + 0x1278;
  *((s32 *) (((u8 *) sprite) + 0x14)) = (*((s32 *) (((u8 *) body) + 0x08))) - ((*((s32 *) (cameraXBase + cameraOffset)) + 0x8000) & 0xFFFF0000);

  cameraOffset = (gMainWorkspace.cameraIndex + 1) * 0x40;
  cameraYBase = cameraTable + 0x127C;
  *((s32 *) (((u8 *) sprite) + 0x18)) = (*((s32 *) (((u8 *) body) + 0x0C))) - ((*((s32 *) (cameraYBase + cameraOffset)) + 0xFFFF8000) & 0xFFFF0000);
}
