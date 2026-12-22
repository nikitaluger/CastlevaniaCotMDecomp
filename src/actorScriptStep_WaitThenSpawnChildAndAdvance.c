extern s32 stepDelayTimer(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void createChildObject(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
struct S_02025FF0_1864 { u8 _0[0x1864]; u32 v; };
extern struct S_02025FF0_1864 gMainWorkspace;

/*
 * When the actor's delay timer finishes, starts the next effect timer script,
 * spawns child object 0x7F from the workspace object, clears the current script
 * step byte, and advances the script. Always updates the sprite screen position.
 */
void actorScriptStep_WaitThenSpawnChildAndAdvance(void *arg0)
{
  s32 *scriptCallback;
  u8 *self = (u8 *)arg0;
  u8 *motion = *(u8 **)(self + 0x6C);
  u8 *pos = motion + 4;
  u8 *sprite = *(u8 **)(self + 0x38);
  u8 *timer = motion + 0x20;
  s32 done = stepDelayTimer(timer, sprite);

  if (done == 0)
  {
    startEffectTimer(timer, 0, (void *)0x08507E1C);
    stepDelayTimer(timer, sprite);
    createChildObject(gMainWorkspace.v, 0x7F);
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = (u8) done;
    scriptCallback = &(*((s32 *) 0x08671BB0));
    invokeScriptStep(self + 0x18, self + 0x22, *scriptCallback);
  }
  setSpriteScreenPosition(sprite, pos);
}
