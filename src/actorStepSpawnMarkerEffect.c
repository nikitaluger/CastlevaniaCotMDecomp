extern s32 changeAnimationFrame(s32, s32, s32, s32, s32);
extern s32 signOf(s32);
extern s32 spawnMarkerEffect(s32, s32);
extern s32 invokeScriptStep(void *, void *, s32);

/* Plays the entity's frame-0 animation, flips its sprite horizontally when it
 * lies left of the camera target, spawns an effect at its position, then clears
 * the current script step's action byte and advances the script. */
/**
 * Actor script step: plays the entity's frame-0 animation, flips its sprite horizontally when it lies
 * left of the camera target, spawns a marker effect at its position, then clears the step's action
 * byte and advances the script through the callback table.
 */
void actorStepSpawnMarkerEffect(void *entity)
{
  u8 *self = (u8 *)entity;
  void *sprite = *(void **)(self + 0x38);
  void *actorData = *(void **)(self + 0x3C);
  u8 *animation;
  s32 one;
  animation = (u8 *)actorData + 0x34;
  *(s32 *)((u8 *)actorData + 0x48) = 0;
  one = 1;
  changeAnimationFrame((s32)sprite, (s32)animation, 0, 0, one);
  if (signOf(*(s32 *)((u8 *)actorData + 8)) > 0) {
    u16 attr1 = *(vu16 *)((u8 *)sprite + 2);
    *(u16 *)((u8 *)sprite + 2) = 0x10 | attr1;
  } else {
    *(u16 *)((u8 *)sprite + 2) &= 0xFFEF;
  }
  spawnMarkerEffect(*(s32 *)((u8 *)actorData + 8), *(s32 *)((u8 *)actorData + 0xC));
  *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
  {
    const s32 *callbackSlot = (const s32 *)0x08671BB0;
    invokeScriptStep(self + 0x18, self + 0x22, *callbackSlot);
  }
}
