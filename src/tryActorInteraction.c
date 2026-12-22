struct S_25FF0 { u8 pad[0x24]; u32 f24; u16 f28; };
extern struct S_25FF0 gMainWorkspace;
extern u16 gGameStatus[];
extern u16 gCameraState[];
extern u32 gScriptStepCallbacks;
extern s32 sub_08084500(void *, void *, void *);
extern void sub_08085440(void *, void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
struct P130 { u8 pad[0x0E]; u16 f0E; u8 pad2[6]; u16 f16; };

/**
 * Runs a map actor's interaction action when the interaction button is pressed. It gates on the
 * actor's action state (work+0x9C == 4 means busy), runs the actor update and phase-change dispatch,
 * primes the script state and advances script step 10; returns 1 when the action ran, 0 otherwise.
 */
s32 tryActorInteraction(u8 *actor, u8 *actorCtx, u8 *work, u8 *unusedPos)
{
  u32 *callbackTable;
  u16 *gameStatus = gGameStatus;
  u8 *scriptState;
  u8 *actorCopy;
  u8 zero8;
  u32 zero32;
  if ((*((s32 *) (work + 0x9C))) == 4) { goto ret0; }
  if (gMainWorkspace.f24 != 0)
  {
    if ((gMainWorkspace.f28 & gameStatus[0xEF * 2]) != 0) { goto ok; }
    goto ret0;
  }
  else
  {
    do { if ((gCameraState[0x146C / 2] & gameStatus[0xEF * 2]) == 0) { goto ret0; } } while (0);
  if ((((s32)unusedPos & ~(s32)unusedPos) != 0)) { unusedPos = 0; }
  }
  ok:
  sub_08084500(actor, actorCtx, work);
  *((s32 *) (work + 0x70)) = 1;
  sub_08085440(actorCopy = actor, actorCtx, work, 10);
  ((struct P130 *)*((struct P130 **)(work + 0x130)))->f0E = gameStatus[0xB8 * 2];
  zero8 = 0;
  zero32 = 0;
  ((struct P130 *)*((struct P130 **)(work + 0x130)))->f16 = 30;
  *((s32 *) (work + 0x48)) = zero32;
  *((u8 *) ((actorCopy + ((*((s16 *) (actorCopy + 0x22))) * 2)) + 0x19)) = zero8;
  callbackTable = &gScriptStepCallbacks;
  scriptState = actorCopy + 0x18;
  {
    u32 *callbackSlot = callbackTable;
    sub_080C31E8(scriptState, actorCopy + 0x22, 10, *callbackSlot);
  }
  return 1;
  ret0:
  return 0;
}
