extern void sub_08003740(void *a);
extern void sub_08005E80(s32 a);
extern void sub_080168C4(void);
extern void *sub_080168F8(void);
extern void sub_0806D330(void *a, void *b);
extern s32 sub_0806D518(void *a, void *b, void *c);
extern void sub_0806D588(void *a, void *b);
extern void sub_080C31E0(void *a, s32 b);
extern void sub_080C31E4(void *a, void *b, s32 c);
extern u8 D_02025FF0[];
extern u8 D_000018C2[];
extern u8 D_0000173A[];
extern u8 D_000014ED[];
struct MainObj
{
  u8 _00[0x14];
  u32 scriptTable;
  u8 _18[0x0A];
  s16 index;
  u32 updateCb;
  u8 _28[0x10];
  u32 target;
  u8 _3C[0x30];
  u32 state;
};
struct EffectHeader
{
  u8 _00[0x04];
  s32 f04;
  u8 _08[0x18];
  u32 f20;
};
struct GfxDesc
{
  u8 _00[0x16];
  u16 f16;
};
struct EffectState
{
  u8 _00[0x04];
  s32 f04;
  s32 f08;
  s32 f0C;
  s32 f10;
  s32 f14;
  u8 _18[0x14];
  struct GfxDesc *gfx;
  u8 _30[0x1C];
  void *f4C;
  u8 f50;
};
struct Target
{
  u16 f00;
};

/** Updates a falling effect object: advances motion/timers, locates its graphics
 * entry to bind runtime state, then either advances the script callback or
 * cleans up based on global state. */
void updateFallingEffectState(struct MainObj *self)
{
  struct EffectHeader *effect;
  struct EffectState *effectState;
  struct Target *target;
  struct EffectState *state;
  u8 *stepTimer;
  void *found;
  u8 b;
  s32 *cbTable;
  effect = (struct EffectHeader *) self->state;
  effectState = (struct EffectState *) (((u8 *) effect) + 4);
  target = (struct Target *) self->target;
  state = effectState;
  if (sub_0806D518(self, target, state) != 0)
  {
    return;
  }
  state->f0C = state->f0C + 0x4000;
  if (state->f0C > 0x80000)
  {
    state->f0C = 0x80000;
  }
  effect->f04 = effect->f04 + state->f08;
  state->f04 = state->f04 + state->f0C;
  state->f14 = state->f14 - 1;
  if (state->f14 == 0)
  {
    sub_08005E80(0x14C);
    state->f14 = 0x1E;
  }
  sub_080168C4();
  stepTimer = ((u8 *) effect) + 0x20;
  while ((found = sub_080168F8()) != 0)
  {
    { do { if ((*((void **) (((u8 *) found) + 8))) == ((void *) effectState->gfx))
    {
      goto found;
    } } while (0); }
  }

  common:
  effect = (struct EffectHeader *) D_02025FF0;

  target->f00 = *((u16 *) (((u8 *) effect) + (0x000018C2)));
  do { sub_08003740(stepTimer);
  sub_0806D588(target, state); } while (0);
  if ((*((u8 *) ((0x0000173A) + ((u8 *) effect)))) == 0x1C)
  {
    goto fail;
  }
  if (((*((u8 *) (((u8 *) effect) + (0x000014ED)))) != 0) || ((*((s32 *) (((u8 *) effect) + 0x10))) == 0))
  {
    goto ok;
  }
  fail:
  sub_080C31E0(self, self->updateCb);

  return;
  found:
  effectState->f4C = found;

  b = *((u8 *) (((u8 *) found) + 1));
  effectState->f50 = b;
  effectState->gfx->f16 = 5;
  state->f10 = 0x12C;
  state->f14 = 1;
  *((u8 *) ((((u8 *) self) + (self->index * 2)) + 0x19)) = 0;
  cbTable = (s32 *) 0x08671BB0;
  do { do { do { sub_080C31E4(((u8 *) self) + 0x18, ((u8 *) self) + 0x22, *cbTable); } while (0); } while (0); } while (0);
  goto common;
  ok:
  sub_0806D330(self, target);

}
