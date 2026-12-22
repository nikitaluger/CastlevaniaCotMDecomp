struct S_02025FF0
{
  u8 _0x000[0x10];
  s32 flags10;
  u8 _0x014[0x14ED - 0x14];
  u8 state14ED;
  u8 _0x14EE[0x173A - 0x14EE];
  u8 state173A;
  u8 _0x173B[0x18C2 - 0x173B];
  u16 gfxFlag;
};
extern struct S_02025FF0 gMainWorkspace;
s32 applyAreaSpecialBehavior(void *, void *, void *);
void stepDelayTimer(void *, void *);
void cullOffscreenEntity(void *, void *);
void sub_080C31E0(void *, s32);

/**
 * Per-frame update for an area actor: moves its sprite, applies the area's special behavior, runs its
 * delay timer and either invokes the actor's callback or culls it when it is offscreen.
 */
void updateAreaActor(void *actor)
{
  void *linkedChild;
  void *motionState;
  void *sprite;
  linkedChild = *((void **) (((s8 *) actor) + 0x6C));
  motionState = ((s8 *) linkedChild) + 4;
  sprite = *((void **) (((s8 *) actor) + 0x38));
  if (((applyAreaSpecialBehavior(actor, sprite, motionState) > 0) || ((*((s32 *) (((s8 *) sprite) + 0x14)) = (*((s32 *) (((s8 *) sprite) + 0x14))) + 0xFFFC0000, *((s32 *) (((s8 *) sprite) + 0x18)) = (*((s32 *) (((s8 *) sprite) + 0x18))) + 0x000C0000, *((u16 *) sprite) = gMainWorkspace.gfxFlag, stepDelayTimer(((s8 *) linkedChild) + 0x20, sprite), gMainWorkspace.state173A == 0x1C))) || ((gMainWorkspace.state14ED == 0) && (gMainWorkspace.flags10 != 0)))
  {
    do { sub_080C31E0(actor, *((s32 *) (((s8 *) actor) + 0x24))); } while (0);
  }
  else
  {
    cullOffscreenEntity(actor, sprite);
  }
}
