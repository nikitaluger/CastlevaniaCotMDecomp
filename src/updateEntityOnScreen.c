s32 stepAnimationTrack(void *, void *);
s32 advanceMotion(void *, s32);
s32 updateObjectDisplayState(void *, void *);
s32 isOutsideCameraBounds(s32, s32);
s32 sub_080C31E0(void *, void *);

struct ScrollTableIndex { u8 pad[0x18A8]; u8 index; };
extern struct ScrollTableIndex gMainWorkspace;
extern u8 gCameraState[];

/* Entity update: if it has left the camera rectangle, despawn it through its
 * cleanup callback; otherwise apply its display state and, when not already
 * handled, advance its animation and motion; then write camera-relative
 * coordinates into the sprite actor. */
/* Entity update: if it has left the camera rectangle, despawn it through its cleanup callback; otherwise apply its display state and, when not already handled, advance its animation and motion; then write camera-relative coordinates into the sprite actor. */ void updateEntityOnScreen(void *arg0)
{
  void *self = arg0;
  void *actor;
  void *enemy;
  void *enemyData;
  u8 *coordTable;
  u32 off;
  u8 *xTable;
  u8 *yTable;

  actor = *((void **) (((u8 *) self) + 0x38));
  enemy = *((void **) (((u8 *) self) + 0x3C));
  enemyData = ((u8 *) enemy) + 0x34;

  if (isOutsideCameraBounds(*((s32 *) (((u8 *) enemy) + 0x08)), *((s32 *) (((u8 *) enemy) + 0x0C))) == 1)
  {
    sub_080C31E0(self, *((void **) (((u8 *) self) + 0x24)));
    return;
  }

  if (updateObjectDisplayState(actor, enemy) == 0)
  {
    stepAnimationTrack(actor, enemyData);
    advanceMotion(enemy, 0x16C1);
  }

  coordTable = gCameraState;
  off = (gMainWorkspace.index + 1) * 0x40;
  xTable = coordTable + 0x1278;
  *((s32 *) (((u8 *) actor) + 0x14)) = (*((s32 *) (((u8 *) enemy) + 0x08))) - ((*((s32 *) (xTable + off)) + 0x8000) & 0xFFFF0000);

  off = (gMainWorkspace.index + 1) * 0x40;
  yTable = coordTable + 0x127C;
  *((s32 *) (((u8 *) actor) + 0x18)) = (*((s32 *) (((u8 *) enemy) + 0x0C))) - ((*((s32 *) (yTable + off)) + 0xFFFF8000) & 0xFFFF0000);
}
