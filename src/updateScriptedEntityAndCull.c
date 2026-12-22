struct S_02025FF0
{
  u8 _0x000[0x10];
  s32 field10;
  u8 _0x014[0x14ED - 0x14];
  u8 field14ED;
  u8 _0x14EE[0x173A - 0x14EE];
  u8 field173A;
  u8 _0x173B[0x18C2 - 0x173B];
  u16 field18C2;
};
extern struct S_02025FF0 gMainWorkspace;
s32 checkGlobalStateChange(void *, void *, void *);
s32 stepDelayTimer(void *, void *);
void cullOffscreenEntity(void *, void *);
void sub_0806D588(void *, void *);
void sub_080C31E0(void *, s32);

/* Spawn a child actor for a script step: after spawn/capacity and timer checks,
 * copy the global display word and the work's position into it, then bail out
 * on bad global state or an out-of-range position before finalizing the child. */
/**
 * Per-frame update of a scripted child entity: bail out when the global state check asks to pause or
 * leave, copy the workspace display word into the sprite, tick the work's delay timer and hand control
 * back to the actor's script handler when it expires or a room change / pending global flag is seen;
 * otherwise apply the work position and cull the sprite when it leaves the screen.
 */
void updateScriptedEntityAndCull(void *actor)
{
  void *workState;
  void *position;
  void *sprite;
  workState = *((void **) (((s8 *) actor) + 0x6C));
  position = ((s8 *) workState) + 4;
  sprite = *((void **) (((s8 *) actor) + 0x38));
  if (checkGlobalStateChange(actor, sprite, position) != 0) {
    return;
  }
  *((u16 *) sprite) = gMainWorkspace.field18C2;
  if (stepDelayTimer(((s8 *) workState) + 0x20, sprite) == 0) {
    sub_080C31E0(actor, *((s32 *) (((s8 *) actor) + 0x24)));
    return;
  }
  sub_0806D588(sprite, position);
  if (gMainWorkspace.field173A == 0x1C) {
    sub_080C31E0(actor, *((s32 *) (((s8 *) actor) + 0x24)));
    return;
  }
  if (gMainWorkspace.field14ED == 0 && gMainWorkspace.field10 != 0) {
    sub_080C31E0(actor, *((s32 *) (((s8 *) actor) + 0x24)));
    return;
  }
  cullOffscreenEntity(actor, sprite);
}
