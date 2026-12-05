extern void stepDelayTimer(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern s32 getTileAttrAtPos(void *, s32, s32);
extern s32 getMapTileAttribute(void *, s32, s32);
extern s32 scriptSetupEnemyParam(void *, void *, void *, void *);
extern s32 computeFacingTableValue(void *, void *, void *);
extern void sub_0806A884(void *, void *);
extern void resetActorForm(void *, void *);
extern s32 syncViewPosition(void *, void *);
extern void resetActionResultState(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void startScreenTransition(void);
extern void sub_0806AB04(void *, void *, void *, void *);
extern s32 sub_0806BCD8(void *, void *, void *, void *);
extern void sub_080C31E8(void *, void *, u16, void *);
struct G_25FF0
{
  u8 _0[0x24];
  u32 f24;
  u16 f28;
  u16 f2A;
  u8 _2C[0x14AC - 0x2C];
  u32 f14AC;
  u8 _14B0[0x14ED - 0x14B0];
  u8 f14ED;
  u8 _14EE[0x18A8 - 0x14EE];
  u8 f18A8;
};
struct G_25368
{
  u8 _0[0x3BC];
  u16 f3BC;
  u16 f3BE;
  u8 _3C0[2];
  u16 f3C2;
};
struct G_21E90
{
  u8 _0[0x146C];
  u16 f146C;
  u16 f146E;
};
extern struct G_25FF0 gMainWorkspace;
extern struct G_25368 gGameStatus;
extern struct G_21E90 gCameraState;
extern u8 gTilemapPages[];
extern u8 D_084A67AC[];
extern u8 D_084A67C0[];
extern u8 D_084A67F4[];
extern void *gScriptStepCallbacks;
#define sub_080C31E8(a, b, c, d) do { void **nv = &gScriptStepCallbacks; sub_080C31E8((a), (b), (c), *nv); } while (0)



void sub_08067CCC(u8 *arg0)
{
  u8 *p = *((u8 **) (arg0 + 0x6C));
  u8 *r7 = p + 4;
  u8 *new_var3;
  void *r10 = *((void **) (arg0 + 0x38));
  u8 *r8 = r7;
  u8 *var_r4;
  struct G_25FF0 *new_var4;
  u8 *new_var5;
  s32 temp_r0_2;
  s32 temp_r1;
  u16 temp_r6;
  u8 temp_r6_3;
  s32 temp_r6_2;
  u16 temp_r0_3;
  volatile int new_var;
  u8 *new_var2;
  s16 *temp;
  if (syncViewPosition(r8, r8) != 0)
  {
    return;
  }
  do { do { resetActionResultState(arg0, r10, r8, r8); } while (0); } while (0);
  if (gMainWorkspace.f24 != 0)
  {
    if (!(gMainWorkspace.f28 & gGameStatus.f3BC))
    {
      goto block_7;
    }
    goto block_6;
  }
  if (gCameraState.f146C & gGameStatus.f3BC)
  {
    block_6:
    var_r4 = r7 + 0x28;

    do
    {
      startEffectTimer(var_r4, 0, D_084A67C0);
    }
    while (0);
    *((s32 *) (r7 + 0xB8)) = 0;
    temp = (s16 *) (arg0 + 0x22);
    *(((u8 *) (((*temp) * 2) + ((u32) arg0))) + 0x19) = 0;
    sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x26, gScriptStepCallbacks);
    goto end;
  }
  block_7:
  if (gMainWorkspace.f24 != 0)
  {
    if (!(gMainWorkspace.f28 & gGameStatus.f3BE))
    {
      goto block_20;
    }
    goto block_12;
  }

  if (!(gCameraState.f146C & gGameStatus.f3BE))
  {
    goto block_20;
  }
  block_12:
  if (gMainWorkspace.f24 != 0)
  {
    new_var4 = &gMainWorkspace;
    if (!((*new_var4).f2A & 0x80))
    {
      goto block_20;
    }
    goto block_16;
  }

  new_var3 = arg0 + 0x22;
  if (gCameraState.f146E & 0x80)
  {
    new_var2 = gTilemapPages;
    new_var2 = new_var2 + ((*new_var4).f18A8 << 6);
    block_16:
    if (((!(0x1000 & getTileAttrAtPos(new_var2, *((s32 *) r7), (*((s32 *) (r7 + 4))) + 0x10000))) && (!getTileAttrAtPos(gTilemapPages + (gMainWorkspace.f18A8 << 6), (*((s32 *) r7)) - (*((s32 *) (r7 + 0x38))), (*((s32 *) (r7 + 4))) + 0x10000))) && ((temp_r6 = 0x1000 & getTileAttrAtPos(gTilemapPages + (gMainWorkspace.f18A8 << 6), (*((s32 *) r7)) + (*((s32 *) (r7 + 0x38))), (*((s32 *) (r7 - (-4)))) + 0x10000), temp_r6 == 0)))
    {
      *((s32 *) (r8 + 4)) += 0x20000;
      *((s32 *) (r7 + 0x40)) = temp_r6;
      *((s32 *) (r7 + 0x4C)) = 1;
      var_r4 = r7 + 0x28;
      startEffectTimer(var_r4, 0, D_084A67F4);
      new_var = (u8) temp_r6;
      *(((u8 *) (((*((s16 *) (arg0 + 0x22))) * 2) + ((u32) arg0))) + 0x19) = new_var;
      new_var5 = arg0 + 0x18;
      sub_080C31E8(new_var5, arg0 + 0x22, 0x23, gScriptStepCallbacks);
    }
    else
    {
      goto block_20;
    }

  }
  else
  {
    block_20:
    temp_r0_2 = scriptSetupEnemyParam(arg0, r10, r7, r8);

    var_r4 = r7 + 0x28;
    if (temp_r0_2 != 0)
    {
      goto end;
    }
    else
      if (computeFacingTableValue(r10, r7, r8) != 0)
    {
      *((s32 *) (r7 + 0x68)) = 1;
      startEffectTimer(var_r4, 0, D_084A67AC);
      *(((u8 *) (((*((s16 *) ((s16 *) ((arg0) + 0x22)))) * 2) + ((u32) arg0))) + 0x19) = (u8) temp_r0_2;
      sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x25, gScriptStepCallbacks);
        var_r4 = r7 + 0x28;
    }
    else
    {
      if ((*new_var4).f24 != 0)
      {
        if (!(gMainWorkspace.f28 & gGameStatus.f3C2))
        {
          goto block_29;
        }
        goto block_28;
      }
      if (gCameraState.f146C & gGameStatus.f3C2)
      {
        if (1)
        {
        }
        block_28:
        startScreenTransition();

          var_r4 = r7 + 0x28;
      }
      else
      {
        block_29:
        if ((*new_var4).f24 != 0)
        {
          if (!(gMainWorkspace.f2A & 0x40))
          {
            goto block_35;
          }
          goto block_33;
        }

        if (gCameraState.f146E & 0x40)
        {
          block_33:
          if ((0x3F & getMapTileAttribute(gTilemapPages + (gMainWorkspace.f18A8 << 6), *((s32 *) r7), (*((s32 *) (r7 + 4))) + 0x10000)) == 0x15)
          {
            *(((u8 *) (((*((s16 *) (arg0 + 0x22))) * 2) + ((u32) arg0))) + 0x19) = 0;
            sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x2F, gScriptStepCallbacks);
          }
          else
          {
            goto block_35;
          }

            var_r4 = r7 + 0x28;
        }
        else
        {
          block_35:
          if ((*new_var4).f24 != 0)
          {
            if (!(gMainWorkspace.f2A & 0x40))
            {
              goto block_42;
            }
            goto block_39;
          }

          if (((u16) (gCameraState.f146E)) & 0x40)
          {
            block_39:
            if (((0x3F & getMapTileAttribute(gTilemapPages + ((*new_var4).f18A8 << 6), *((s32 *) r7), (*((s32 *) (r7 + 4))) + 0x10000)) == 0x14) && ((temp_r1 = (*new_var4).f14AC, temp_r1 == 0)))
            {
              *(((u8 *) (((*((s16 *) new_var3)) * 2) + ((u32) arg0))) + 0x19) = (u8) temp_r1;
              sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x30, gScriptStepCallbacks);
            }
            else
            {
              goto block_42;
            }

              var_r4 = r7 + 0x28;
          }
          else
          {
            block_42:
            *((u16 *) (r7 + 0xCC)) = 8 | (*((u16 *) (r7 + 0xCC)));

              var_r4 = r7 + 0x28;
          }
        }
      }
    }
  }
  end:
  sub_0806AB04(arg0, r10, r7, r8);

  if ((*((s32 *) (r7 + 0x40))) == 0)
  {
    ;
    if ((*((s32 *) (r7 + 0x4C))) == 0)
    {
      startEffectTimer(var_r4, 0, D_084A67F4);
      *(((u8 *) (((*((s16 *) (arg0 + 0x22))) * 2) + ((u32) arg0))) + 0x19) = (u8) (*((s32 *) (r7 + 0x4C)));
      sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x23, gScriptStepCallbacks);
    }
  }
  sub_0806A884(r10, r8);
  temp_r6_3 = gMainWorkspace.f14ED;
  if ((temp_r6_3 == 0) && ((*((u8 *) (arg0 + 0x18))) == 0x24))
  {
    resetActorForm(r10, r7);
    *(((u8 *) (((*((s16 *) (arg0 + 0x22))) * 2) + ((u32) arg0))) + 0x19) = temp_r6_3;
    sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 4, gScriptStepCallbacks);
  }
  do
  {
    do
    {
      do
      {
        stepDelayTimer(var_r4, r10);
      }
      while (0);
    }
    while (0);
  }
  while (0);
  *((s32 *) (r7 + 0xC4)) = (temp_r0_3 = (u16) sub_0806BCD8(arg0, r10, r7, r8));
  if (temp_r0_3 != 0)
  {
    stepDelayTimer(var_r4, r10);
    *(((u8 *) (((*((s16 *) (arg0 + 0x22))) * 2) + ((u32) arg0))) + 0x19) = 0;
    do { do { sub_080C31E8(arg0 + 0x18, arg0 + 0x22, *((s32 *) (r7 + 0xC4)), gScriptStepCallbacks); } while (0); } while (0);
  }
  sub_0806C6B0(arg0, r10, r7, r8);
}

