/* Animation step of a scripted actor: while the phase counter of the current
 * script step is above 7, play animation 0x1B on the actor's sprite and advance
 * it, clearing the linked object's state byte when the sprite switched away
 * from that animation.  Once the animation-state flags request it (bit 1),
 * clear the step's state and phase bytes and dispatch the step callback through
 * the Thumb trampoline _call_via_r3. */
s32 setAnimationFrame(void *, s32, s32, s32);
s32 stepAnimationTrack(void *, s32);
s32 _call_via_r3(void *, void *, s32, s32);
void updateActorAnimationState(void *actor)
{
  s32 gfxState;
  s32 *stepCallbacks;
  void *workState;
  void *sprite;
  sprite = *((void **) (((s8 *) actor) + 0x38));
  workState = *((void **) (((s8 *) actor) + 0x3C));
  gfxState = workState + 0x34;
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)))) > 7U)
  {
    setAnimationFrame(sprite, gfxState, 0x1B, 0);
    stepAnimationTrack(sprite, gfxState);
    if ((*((u16 *) (((s8 *) sprite) + 0x28))) != 0x1B)
    {
      *((s8 *) (((s8 *) (*((void **) (((s8 *) actor) + 0x28)))) + 0x4C)) = 0;
    }
    if (2 & (*((u8 *) (((s8 *) workState) + 0x34))))
    {
      *((s8 *) (((s8 *) actor) + 0x4C)) = 0;
      *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0;
      stepCallbacks = &(*((s32 *) 0x08671BD0));
      _call_via_r3(actor + 0x18, actor + 0x22, 0, *stepCallbacks);
    }
  }
}
