extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 divInt32(s32, s32);
extern s32 sub_080C31E0(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gTrigFuncTable;
extern s32 gScriptCallbackTable;

/* Set an oscillating velocity from a sine lookup of the step counter, choose
 * the direction sign from the sprite flag, start frame 0 and advance the script. */
/**
 * Drives a sine sway on an object: restarts its animation, sets a direction value chosen by the sprite
 * flip flag, converts the step counter to a 16-bit angle (one cycle every 0x50 steps, offset a quarter
 * turn), scales the trig-table result by 16 and adds it to the stored base velocity, then bumps the
 * counter and advances the script.
 */
void applySineSwayVelocity(void *arg0)
{
  u8 *self = arg0;
  void *sprite;
  u8 *state;
  s32 *callbackTable;
  u8 *anim;
  u8 *extra;
  u32 zero;
  s32 *tableEntry;
  s32 angle;
  s32 directionMask;
  s32 sway;

  sprite = *((void **) (self + 0x38));
  state = *((u8 **) (self + 0x3C));
  anim = state + 0x34;
  extra = state + 0x48;
  zero = 0;
  *((u32 *) (extra + 0x08)) = zero;
  directionMask = 0xC000;
  *((u32 *) (state + 0x10)) = directionMask;
  if (!((*((u16 *) (((u8 *) sprite) + 0x02))) & 0x10))
  {
    *((u32 *) (state + 0x10)) = -directionMask;
  }
  setAnimationFrame(sprite, anim, 0, 1);
  tableEntry = &gTrigFuncTable;
  angle = divInt32((*((u32 *) (extra + 0x08))) << 16, 0x50);
  angle = angle + 0x4000;
  sway = sub_080C31E0(angle, *tableEntry);
  sway = sway << 4;
  *((u32 *) (state + 0x0C)) = (*((u32 *) (extra + 4))) + sway;
  *((u32 *) (extra + 0x08)) = (*((u32 *) (extra + 0x08))) + 1;
  *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = zero;
  callbackTable = &gScriptCallbackTable;
  tableEntry = callbackTable;
  invokeScriptStep(self + 0x18, self + 0x22, *tableEntry);
}
