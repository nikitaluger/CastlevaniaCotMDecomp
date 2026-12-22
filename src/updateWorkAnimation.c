extern s32 stepDelayTimer(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern void sub_0806D588(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Low part of the main game state; mode at 0x1C. */
struct S_02025FF0_1C
{
  u8 _0[0x1C];
  u32 mode;
};
extern struct S_02025FF0_1C gMainWorkspace;

/* Scripted object update: once the work animation finishes, restart it from
 * the data at 0x08507DEC, set the game mode to 8, reset the script step and
 * run the next script command; then copy the work position into the sprite. */
/**
 * Scripted object update: when the work animation's delay timer has expired it restarts the animation
 * from its descriptor, sets the game mode to 8, resets the script step counter and runs the next
 * script command; finally it copies the work position into the sprite.
 */
void updateWorkAnimation(void *owner)
{
  s32 *handlerTable;
  u8 *entity = (u8 *)owner;
  u8 *work = *((u8 **)(entity + 0x6C));
  u8 *pos = work + 4;
  u8 *sprite = *((u8 **)(entity + 0x38));
  u8 *timer = work + 0x20;
  s32 done = stepDelayTimer(timer, sprite);
  if (done == 0)
  {
    startEffectTimer(timer, 0, (void *)0x08507DEC);
    stepDelayTimer(timer, sprite);
    gMainWorkspace.mode = 8;
    *((u8 *)((entity + ((*((s16 *)(entity + 0x22))) * 2)) + 0x19)) = (u8)done;
    handlerTable = &(*((s32 *)0x08671BB0));
    invokeScriptStep(entity + 0x18, entity + 0x22, *handlerTable);
  }
  sub_0806D588(sprite, pos);
}
