s32 stepAnimationTrack(void *, void *);
s32 sub_080C31E0(void *, void *);
struct ScrollState
{
  u8 _pad[0x18A8];
  u8 cameraIndex;
};
extern struct ScrollState gMainWorkspace;
extern u8 gCameraState[];

/* Reposition a sprite from the camera-scroll table: read the scroll index at
 * gMainWorkspace+0x18A8, index the x/y offset tables (+0x1278/+0x127C) by
 * (index+1)*64, subtract the rounded values from the entity's x/y, then tick
 * the animation and switch the state handler when animation flag 2 is set. */
/**
 * Positions an actor's sprite relative to the camera: reads the camera index from gMainWorkspace,
 * looks up the x/y scroll offsets in gCameraState at (cameraIndex + 1) * 64, subtracts them (rounded
 * to whole fixed-point units) from the actor's world position, ticks the animation track, and switches
 * the state handler when animation flag 2 is set.
 */
void repositionActorByCameraScroll(void *actor)
{
  void *self = actor;
  void *sprite;
  void *animState;
  u8 *cameraScroll;
  u8 *xScrollTable;
  u8 *yScrollTable;
  int scrollOffsetAgain;
  u32 scrollOffset;
  s32 scrollValue;
  sprite = *((void **) (((u8 *) self) + 0x38));
  animState = *((void **) (((u8 *) self) + 0x3C));
  cameraScroll = gCameraState;
  scrollOffset = (gMainWorkspace.cameraIndex + 1) << 6;
  xScrollTable = cameraScroll + 0x1278;
  scrollValue = *((s32 *) (xScrollTable + scrollOffset));
  *((s32 *) (((u8 *) sprite) + 0x14)) = (*((s32 *) (((u8 *) self) + 0x4C))) - ((s32) ((scrollValue + 0x8000) & 0xFFFF0000));
  scrollOffsetAgain = (gMainWorkspace.cameraIndex + 1) << 6;
  scrollOffset = scrollOffsetAgain;
  yScrollTable = cameraScroll + 0x127C;
  ;
  *((s32 *) (((u8 *) sprite) + 0x18)) = (*((s32 *) (((u8 *) self) + 0x5C))) - ((s32) (((*((s32 *) (yScrollTable + scrollOffset))) + 0xFFFF8000) & 0xFFFF0000));
  stepAnimationTrack(sprite, animState);
  if ((*((u8 *) animState)) & 2)
  {
    sub_080C31E0(self, *((void **) (((u8 *) self) + 0x24)));
  }
}
