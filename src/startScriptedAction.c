extern void allocWorkSlot(void *a, s32 b, s32 c, s32 d);
extern s32 scaleByRandom(s32 a);
extern void sub_080C31E0(void *a, void *b);
extern void invokeScriptStep(void *a, void *b, u32 c);
extern u32 gScriptCallbackTable;
/* First step of an entity's scripted action: allocates its 4-byte work state,
 * restarts its animation with a random delay, clears the current step byte,
 * runs the script interpreter and dispatches the handler for the new step. */
/**
 * Starts an entity's scripted action: allocates its 4-byte work state, seeds a random delay into the
 * work timer, clears the current step slot, runs the script interpreter and dispatches the handler for
 * the new step; if the work slot cannot be allocated it hands control straight back to the entity's
 * callback.
 */
void startScriptedAction(u8 *actor)
{
  int zero;
  u8 *workState;
  zero = 0;
  allocWorkSlot(actor, zero, 4, 0);
  workState = *((u8 **) (actor + 0x3C));
  if (workState == 0)
  {
    sub_080C31E0(actor, *((void **) (actor + 0x24)));
    return;
  }
  {
    s32 clear = 0;
    s32 zero16 = 0;
    *((u16 *) workState) = (u16) zero16;
    *((s16 *) (workState + 2)) = (s16) (scaleByRandom(0x8D) + 0xB4);
    *((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19)) = clear;
  }
  {
    u32 *callbackTable = &gScriptCallbackTable;
    u8 *scriptLog = actor + 0x18;
    u8 *stepIndexPtr = actor + 0x22;
    u32 stepCallback = *callbackTable;
    invokeScriptStep(scriptLog, stepIndexPtr, stepCallback);
    {
      s16 stepIndex = *((s16 *) (actor + 0x22));
      u8 *stepSlot = (u8 *)((u32)stepIndex * 2 + (u32)actor);
      stepSlot[0x19]++;
      {
        s16 stepIndex2 = *((s16 *) (actor + 0x22));
        u8 *stepEntry = scriptLog + (stepIndex2 * 2);
        sub_080C31E0(actor, ((void **) (*((u32 *) (actor + 0x14))))[stepEntry[0]]);
      }
    }
  }
}
