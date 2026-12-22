struct S66MainWorkspace
{
  u8 _0[0x24];
  u32 useLatchedInput;
  u16 latchedButtons;
};
extern struct S66MainWorkspace gMainWorkspace;
struct S66CameraState
{
  u8 _0[0x146C];
  u16 rawButtons;
};
extern struct S66CameraState gCameraState;
struct S66GameStatus
{
  u8 _0[0x3BE];
  u16 buttonMask;
};
extern struct S66GameStatus gGameStatus;
extern u32 gScriptStepCallbacks;
extern u32 gPoseScriptCallbacks;
extern u32 gMenuScriptCallback;
extern s32 syncViewPosition(void *, void *);
extern void resetActionResultState(void *, void *, void *, void *);
extern void sub_0806AB04(void *, void *, void *, void *);
extern void sub_0806A884(void *, void *);
extern s32 stepDelayTimer(void *, void *);
extern u16 selectTileActionStep(void *, void *, void *, void *);
extern void sub_080C31E8(void *, void *, u16, u32);
extern void invokeScriptStep(void *, void *, u32);
extern void sub_0806C6B0(void *, void *, void *, void *);

/* Per-frame update of a script-driven actor: syncs the view and shared result
 * state, runs tile-collision movement and camera follow, then dispatches the
 * next script step when the actor's delay timer expires or a button is
 * pressed. Finishes with the common actor update tail. */
void updateTileActionActor(u8 *script)
{    u8 *tailArg;

  u8 *data = *(u8 **)(script + 0x6C);
  u8 *work = data + 4;
  void *sprite = *(void **)(script + 0x38);
  struct S66GameStatus *gameStatus;
  u8 *state = work;

  if (syncViewPosition(state, state) != 0)
  {
    return;
  }
  resetActionResultState(script, sprite, state, state);
  sub_0806AB04(script, sprite, state, state);
  if (*(s32 *)(state + 0x40) == 0)
  {
    *(s32 *)(state + 0x4C) = 1;
    *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x19) = 0;
    { const u32 *scriptStepPtr = &gScriptStepCallbacks; sub_080C31E8(script + 0x18, script + 0x22, 4, *scriptStepPtr); }
  }
  sub_0806A884(sprite, state);
  if (stepDelayTimer(data + 0x2C, sprite) == 0)
  {
    s32 delayCounter = *(s32 *)(data + 0xBC) - 1;
    *(s32 *)(data + 0xBC) = delayCounter;
    if (delayCounter != 0)
    {
      *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x19) = 0;
      { const u32 *poseStepPtr = &gPoseScriptCallbacks; invokeScriptStep(script + 0x18, script + 0x22, *poseStepPtr); }
    }
    else
    {
      *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x17) = 0;
      {
        u8 *scriptData = script;
        u8 *scriptIndex = script;
        u32 *callbackTable = &gMenuScriptCallback;
        u16 nextStep;
        scriptData += 0x18;
        scriptIndex += 0x22;
        nextStep = selectTileActionStep(script, sprite, state, state);
        sub_080C31E8(scriptData, scriptIndex, nextStep, *callbackTable);
      }
    }
  }
  if (gMainWorkspace.useLatchedInput != 0)
  {
    gameStatus = &gGameStatus;
    if ((gMainWorkspace.latchedButtons & (*gameStatus).buttonMask) == 0)
    {
      tailArg = script;
      goto end;
    }
  }
  else
  {
    if ((gCameraState.rawButtons & (*gameStatus).buttonMask) == 0)
    {
      tailArg = script;
      goto end;
    }
  }
  *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x17) = 0;
  {
    u8 *scriptData = script;
    u8 *scriptIndex = script;
    u32 *callbackTable = &gMenuScriptCallback;
    u16 nextStep;
    scriptData += 0x18;
    scriptIndex += 0x22;
    nextStep = selectTileActionStep(script, sprite, work, state);
    sub_080C31E8(scriptData, scriptIndex, nextStep, *callbackTable);
  }
tailArg = script;
end:
  sub_0806C6B0(tailArg, sprite, work, state);
}
