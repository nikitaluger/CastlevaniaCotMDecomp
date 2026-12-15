struct S66MainWorkspace
{
  u8 _0[0x24];
  u32 f24;
  u16 f28;
};
extern struct S66MainWorkspace gMainWorkspace;
struct S66CameraState
{
  u8 _0[0x146C];
  u16 f146C;
};
extern struct S66CameraState gCameraState;
struct S66GameStatus
{
  u8 _0[0x3BE];
  u16 f3BE;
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
extern void startScriptStep(void *, void *, u32);
extern void sub_0806C6B0(void *, void *, void *, void *);

void sub_08066A88(u8 *script)
{    u8 *join_arg;

  u8 *actor = *(u8 **)(script + 0x6C);
  u8 *work = actor + 4;
  void *sprite = *(void **)(script + 0x38);
  struct S66GameStatus *new_var;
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
    { const u32 *gScriptStepCallbacks_ptr = &gScriptStepCallbacks; sub_080C31E8(script + 0x18, script + 0x22, 4, *gScriptStepCallbacks_ptr); }
  }
  sub_0806A884(sprite, state);
  if (stepDelayTimer(actor + 0x2C, sprite) == 0)
  {
    s32 timer = *(s32 *)(actor + 0xBC) - 1;
    *(s32 *)(actor + 0xBC) = timer;
    if (timer != 0)
    {
      *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x19) = 0;
      { const u32 *D_08671BC0_ptr = &gPoseScriptCallbacks; startScriptStep(script + 0x18, script + 0x22, *D_08671BC0_ptr); }
    }
    else
    {
      *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x17) = 0;
      {
        u8 *p18 = script;
        u8 *p22 = script;
        u32 *lit = &gMenuScriptCallback;
        u16 rv;
        p18 += 0x18;
        p22 += 0x22;
        rv = selectTileActionStep(script, sprite, state, state);
        sub_080C31E8(p18, p22, rv, *lit);
      }
    }
  }
  if (gMainWorkspace.f24 != 0)
  {
    new_var = &gGameStatus;
    if ((gMainWorkspace.f28 & (*new_var).f3BE) == 0)
    {
      join_arg = script;
      goto end;
    }
  }
  else
  {
    if ((gCameraState.f146C & (*new_var).f3BE) == 0)
    {
      join_arg = script;
      goto end;
    }
  }
  *(u8 *)(script + *(s16 *)(script + 0x22) * 2 + 0x17) = 0;
  {
    u8 *p18 = script;
    u8 *p22 = script;
    u32 *lit = &gMenuScriptCallback;
    u16 rv;
    p18 += 0x18;
    p22 += 0x22;
    rv = selectTileActionStep(script, sprite, work, state);
    sub_080C31E8(p18, p22, rv, *lit);
  }
join_arg = script;
end:
  sub_0806C6B0(join_arg, sprite, work, state);
}
