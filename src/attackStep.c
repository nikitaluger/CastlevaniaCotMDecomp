s32 playSound(s32);
s32 setObjectAnimation(s32, s32, s32, s32);
s32 spawnEffectRing(void *, s32, s32);
s32 invokeScriptStep(void *, void *, s32);

/**
 * Attack-step handler for a scripted actor: starts the attack animation, and once the animation
 * reaches frame 30 plays the hit sound, switches to the strike animation, spawns a ring of six hit
 * effects above the actor and advances the script.
 */
void attackStep(void *actor)
{
  s32 sprite;
  void *workData;
  s32 animPtr;
  s32 *scriptTable;

  sprite = *((s32 *) (((s8 *) actor) + 0x38));
  workData = *((void **) (((s8 *) actor) + 0x3C));
  animPtr = workData + 0x34;
  setObjectAnimation(sprite, animPtr, 0x52, 0);
  if ((*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19))) == 0x1E)
  {
    playSound(0x197);
    setObjectAnimation(sprite, animPtr, 0x5A, 1);
    spawnEffectRing(actor, *((s32 *) (((s8 *) workData) + 8)), (*((s32 *) (((s8 *) workData) + 0xC))) + 0xFFE00000);
    *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = 0;
    scriptTable = (s32 *) 0x08671BB0;
    invokeScriptStep(actor + 0x18, actor + 0x22, *scriptTable);
  }
}
