void buildTrailPath(void *, void *, s32, s32);
void setAnimationFrame(void *, void *, s32, s32);
void sub_08011460(void *, void *, s32);
void invokeScriptStep(void *, void *, void *);

extern void *gScriptCallbackTable;

/**
 * Builds an 8-segment trail path using a spread-dependent angle; after the
 * script step passes 0x3B, sets the animation, applies an offset, and fires
 * the script callback when the animation flag is set.
 */
void updateTrailPathStep(void *actor)
{
  u8 *self = (u8 *)actor;
  void *sprite;
  u8 *body;
  u8 *animState;
  u8 *trailState;
  s32 spread;
  s32 offsetScale;
  s32 step;
  s32 angle;

  sprite = *(void **)(self + 0x38);
  body = *(u8 **)(self + 0x3C);
  animState = body + 0x34;
  trailState = body + 0xA0;

  spread = (s32)(s8)self[0x6C];
  offsetScale = ((spread << 3) - spread) << 11;

  step = *(s16 *)(self + 0x22);
  angle = ((self[step * 2 + 0x19] & 1) << 9);
  angle += 0xC000;
  angle -= offsetScale;

  buildTrailPath(actor, trailState, angle, 0x800);

  step = *(s16 *)(self + 0x22);
  if ((u32)self[step * 2 + 0x19] > 0x3B)
  {
    setAnimationFrame(sprite, animState, 0xA, 0);
    sub_08011460(sprite, animState, 0x20000);
    if (animState[0] & 2)
    {
      step = *(s16 *)(self + 0x22);
      self[step * 2 + 0x19] = 0;
      {
        void **fnaddr = &gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *fnaddr);
      }
    }
  }
}
