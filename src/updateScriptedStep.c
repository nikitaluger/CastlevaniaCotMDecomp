extern void setPolarOffset(void *, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, s32);
/* Set the work state's facing angle to 0x4000, build a downward vector of
 * length 0x4000 at work+0x10/+0x14, increase its y component by 25%, then
 * clear this actor's script-action byte and advance the script. */
/**
 * Runs one script step of a scripted actor each frame: sets its facing angle to 0x4000, builds a
 * downward motion vector and raises its vertical speed by 25%, advances the current step's timer byte,
 * then dispatches that step's command handler through the actor's command table via _call_via_r1.
 */
void updateScriptedStep(void *self)
{
  u8 *actor = (u8 *) self;
  u8 *workState = *((u8 **) (actor + 0x3C));
  const s32 *callback;
  u8 *step;
  *((s32 *) (workState + 0x4C)) = 0x4000;
  setPolarOffset(workState, 0x4000, 0x4000);
  {
    s32 yVel = *((s32 *) (workState + 0x14));
    *((s32 *) (workState + 0x14)) = yVel + (yVel >> 2);
  }
  *((u8 *) ((actor + (((s32) (*((s16 *) (actor + 0x22)))) * 2)) + 0x19)) = 0;
  callback = (const s32 *) 0x08671BB0;
  step = actor + 0x18;
  invokeScriptStep(step, actor + 0x22, *callback);
  *((u8 *) ((actor + (((s32) (*((s16 *) (actor + 0x22)))) * 2)) + 0x19)) += 1;
  step += ((s32) (*((s16 *) (actor + 0x22)))) * 2;
  sub_080C31E0(actor, *((s32 *) (((u8 *) (*((u32 *) (actor + 0x14)))) + ((*((u8 *) step)) * 4))));
}
