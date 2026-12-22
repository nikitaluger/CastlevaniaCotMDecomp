s32 stepDelayTimer(void *, void *);
s32 startEffectTimer(void *, s32, void *);
s32 sub_0806D588(void *, void *);
s32 sub_0806D654(void *);
void invokeScriptStep(void *, void *, s32);
extern void *D_08506428;
extern s32 gScriptCallbackTable;

/* Falling-object update: applies gravity to the fall speed (capped), moves the
 * object down, and when it hits the ground resets the motion and script state
 * and advances the script; then ticks the current script and syncs the sprite. */
/**
 * Falling-object update: applies gravity to the fall speed (capped at terminal velocity), moves the
 * object down, and when it lands resets the motion and script state and advances the script; then
 * ticks the script timer and syncs the sprite position.
 */
void updateFallingObject(void *actor)
{
  u8 *actorBytes = actor;
  void *actorWork = *((void **) (actorBytes + 0x6C));
  void *motion = ((u8 *) actorWork) + 4;
  void *sprite = *((void **) (actorBytes + 0x38));
  s32 *scriptCallbacks;
  *((s32 *) (((u8 *) motion) + 0x0C)) += 0x4000;
  if ((*((s32 *) (((u8 *) motion) + 0x0C))) > 0x80000)
  {
    *((s32 *) (((u8 *) motion) + 0x0C)) = 0x80000;
  }
  *((s32 *) (((u8 *) motion) + 0x04)) += *((s32 *) (((u8 *) motion) + 0x0C));
  if (sub_0806D654(motion) != 0)
  {
    startEffectTimer(((u8 *) actorWork) + 0x20, 0, &D_08506428);
    *((s32 *) (((u8 *) motion) + 0x08)) = 0;
    *((s32 *) (((u8 *) motion) + 0x0C)) = 0;
    *((u8 *) ((actorBytes + ((*((s16 *) (actorBytes + 0x22))) * 2)) + 0x19)) = 0;
    scriptCallbacks = &gScriptCallbackTable;
    invokeScriptStep(actorBytes + 0x18, actorBytes + 0x22, *((s32 *) scriptCallbacks));
  }
  stepDelayTimer(((u8 *) actorWork) + 0x20, sprite);
  sub_0806D588(sprite, motion);
}
