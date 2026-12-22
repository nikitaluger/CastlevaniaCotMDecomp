extern void forceAnimationFrame(s32, s32, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
inline static void setEffectBehaviorReversed(int behavior, s32 effect)
{
  setEffectBehavior(effect, behavior);
}

/* Initialises an actor effect: points its animation at frame 0, sets the
 * effect behaviour to idle, clears its flags and step bytes, then dispatches
 * the current script command and tail-calls the next handler from the
 * actor's function table. */
void initEffectScriptStep(void *actor)
{
  u8 *self = (u8 *) actor;
  void *stepCursor;
  s32 displayObj = *((s32 *) (self + 0x38));
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *effectSlot;
  u8 *flagsPtr;
  u8 zero;
  s16 offset;
  s32 desc = (s32) (work + 0x34);
  effectSlot = work + 0x48;
  forceAnimationFrame(displayObj, desc, 0, 0);
  setEffectBehaviorReversed(0, *((s32 *) (effectSlot + 8)));
  offset = 0;
  flagsPtr = work + 4;
  *((u8 *) (effectSlot + 0x1D)) = 1;
  *((u8 *) (work + 0x69)) = 0;
  *((u8 *) (work + 0x6A)) = offset;
  offset = 0x19;
  {
    u32 flags = *((u16 *) flagsPtr);
    u32 newFlags = 4;
    zero = 0;
    newFlags |= flags;
    *((u16 *) flagsPtr) = newFlags;
  }
  *((u8 *) ((self + (((s32) (*((s16 *) (self + 0x22)))) * 2)) + offset)) = zero;
  {
    void *entry;
    void (*handler)(void *, void *);
    handler = *((void (**)(void *, void *)) 0x08671BB0);
    entry = self + 0x18;
    invokeScriptStep(entry, self + 0x22, (s32) (*((void (**)(void *, void *)) 0x08671BB0)));
    *((u8 *) ((self + (((s32) (*((s16 *) (self + 0x22)))) * 2)) + 0x19)) += 1;
    stepCursor = ((u8 *) entry) + (((s32) (*((s16 *) (self + 0x22)))) * 2);
    (*((void (**)(void *)) ((*((u32 *) (self + 0x14))) + ((*((u8 *) stepCursor)) * 4))))(actor);
  }
}
