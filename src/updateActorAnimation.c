extern s32 scaleByRandom(s32);
extern s32 signOf(s32);
extern s32 getSpriteFacingSign(void *);
extern void invokeScriptStep(void *, void *, s32);

struct SpriteAttrs { u8 pad[2]; u16 flags; };

/* Script step: orient the sprite by facing, randomise two animation timers,
 * clear the step flag and advance this actor's script. */
/**
 * Per-tick animation update for an actor: mirrors the sprite to the actor's facing, reseeds the two
 * random animation timers, clears the per-step fields and dispatches the current script callback.
 */
void updateActorAnimation(void *actor)
{
  u8 *self = (u8 *) actor;
  u8 *sprite = *((u8 **) (self + 0x38));
  int zero;
  u8 *state = *((u8 **) (self + 0x3C));
  u8 *step = state + 0x48;
  u8 zero8;
  s32 *callbackTable;
  if ((*((s16 *) (step + 0x12))) != 0)
  {
    {
      struct SpriteAttrs *attrs = (struct SpriteAttrs *)sprite;
      if (signOf(*((s32 *) (state + 8))) > 0)
        attrs->flags |= 0x10;
      else
        attrs->flags &= 0xFFEF;
    }
    *((u16 *) (step + 0x1A)) = (u16) (scaleByRandom(0x29) + 0x64);
    zero = 0;
    if (getSpriteFacingSign(sprite) > zero)
      *((s32 *) (state + 0x10)) = 0x80 << 7;
    else
      *((s32 *) (state + 0x10)) = (s32) 0xFFFFC000;
    zero8 = zero;
    *((u16 *) (step + 0x14)) = zero;
    *((u16 *) (step + 0x1C)) = (u16) (scaleByRandom(0x3D) + 0x3C);
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = zero8;
    callbackTable = (s32 *) 0x08671BB0;
    invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
  }
}
