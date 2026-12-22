extern void stepDelayTimer(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern void sub_0806D588(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Low part of the main game state; mode at 0x14. */
struct S_02025FF0_14
{
  u8 _0[0x14];
  u32 mode;
};
extern struct S_02025FF0_14 gMainWorkspace;

/* Sprite update: in game mode 0x24, restart the actor's animation from the
 * data at 0x085063F8, clear the sprite's 0x10 flag, reset the script step and
 * run the script handler; then advance the animation timer and copy the
 * actor's position into the sprite. */
/**
 * Per-frame actor sprite update: when the game is in mode 0x24 it restarts the actor's animation,
 * clears the sprite's 0x10 flag, resets the script step counter and runs the current script handler;
 * it then advances the animation delay timer and copies the actor's position into the sprite.
 */
void refreshActorSprite(void *entity)
{
  u8 *self = (u8 *)entity;
  u8 *actor = *((u8 **)(self + 0x6C));
  u8 *actorPos = actor + 4;
  u8 *sprite = *((u8 **)(self + 0x38));
  s32 spriteFlags;
  u16 zero;
  s32 *handlerTable;
  if (gMainWorkspace.mode == 0x24)
  {
    startEffectTimer(actor + 0x20, 0, (void *)0x085063F8);
    *(u32 *)(actorPos + 8) = 0x20000;
    spriteFlags = 0xFFEF & *(u16 *)(sprite + 2);
    zero = 0;
    *(u16 *)(sprite + 2) = spriteFlags;
    *(u32 *)(actorPos + 0x14) = 1;
    *(u8 *)(self + (*(s16 *)(self + 0x22)) * 2 + 0x19) = zero;
    handlerTable = (s32 *)0x08671BB0;
    invokeScriptStep(self + 0x18, self + 0x22, *handlerTable);
  }
  stepDelayTimer(actor + 0x20, sprite);
  sub_0806D588(sprite, actorPos);
}
