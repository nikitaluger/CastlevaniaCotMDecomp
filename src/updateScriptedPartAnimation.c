extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C050C(s32);
extern void invokeScriptStep(void *, void *, s32);
extern s16 D_08100B1C[];      /* animation index per part kind */
extern u8 D_0866FAFC;         /* part handler pointer table (4 bytes per kind) */
extern u8 gScriptedEffectAnimFrames;         /* part parameter table (2 bytes per kind) */

/**
 * Updates one scripted effect part each frame: sets the sprite's animation frame from the part-kind
 * table, and once the effect timer passes its limit plays a cue, resets the timer and part counters,
 * installs the next handler and frame count for the part kind, and advances the actor's script step.
 */
void updateScriptedPartAnimation(void *entity)
{
  u8 *self = entity;
  u8 *sprite = *((u8 **) (self + 0x38));
  u8 *effect = *((u8 **) (self + 0x3C));
  u8 *animState = effect + 0x34;
  u8 *partState = effect + 0x48;
  s16 animIndex = D_08100B1C[*((s32 *) (effect + 0x48))];
  setAnimationFrame(sprite, animState, animIndex, 1);
  if ((*((s32 *) (effect + 0x08))) > 0x024FFFFF) {
    sub_080C050C(0x1BE);
    *((s32 *) (effect + 0x08)) = 0x02500000;
    *((s32 *) (effect + 0x10)) = 0;
    *((u16 *) (partState + 0x12)) = 0;
    *((u16 *) (partState + 0x14)) = 6;
    {
      u8 *partHandlers = &D_0866FAFC;
      s32 kindOffset = (*((s32 *) (effect + 0x48))) << 2;
      *((u32 *) (sprite + 0x24)) = *((u32 *) (partHandlers + kindOffset));
      *((u16 *) (sprite + 0x28)) = *((u16 *) (&gScriptedEffectAnimFrames + kindOffset));
    }
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = 0;
    {
      s32 *callbackTable = (s32 *) 0x08671BB0;
      invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
    }
  }
}
