typedef s32 M2C_UNK;
M2C_UNK allocEffectPart();
M2C_UNK cleanupFailedEffectSpawn(void *);
M2C_UNK playPhaseChangeSound();
M2C_UNK sub_080C31E8(void *, void *, s32, s32);
extern M2C_UNK releaseEffectGroup;
extern M2C_UNK sub_0807192C;
extern M2C_UNK sub_08071970;

// Allocates a child object for the entity, installs one of three update
// callbacks at +0x24 depending on the mode at +0x7C, then does the common
// setup (sound check, timer, per-slot flag clear) and calls the indirect
// callback from the 0x08671BD0 table with mode + 1.
/**
 * Spawns a child effect for the entity: allocates an effect part, installs an update callback chosen
 * by the entity's mode (+0x7C), plays the phase-change sound, arms a 10-frame timer, clears the
 * per-slot flag and dispatches the script step callback with mode+1.
 */
void spawnEffectChild(void *entity)
{
  M2C_UNK *updateCallback;
  s32 effectPart;
  M2C_UNK *callbackTable;
  void *childEffect;

  childEffect = (*((s32 *) (((s8 *) entity) + 0x6C))) + 4;
  effectPart = (*((s32 *) (((s8 *) childEffect) + 0x3C)) = allocEffectPart());
  if (effectPart == 0)
  {
    cleanupFailedEffectSpawn(entity);
    return;
  }
  if ((*((u16 *) (((s8 *) entity) + 0x7C))) == 5)
  {
    if ((*((u16 *) (((s8 *) (entity + 0x7C)) + 8))) == 0)
    {
      *((M2C_UNK **) (((s8 *) childEffect) + 0x18)) = (M2C_UNK *) (*((M2C_UNK **) (((s8 *) entity) + 0x24)));
      updateCallback = &sub_0807192C;
    }
    else
    {
      *((M2C_UNK **) (((s8 *) childEffect) + 0x18)) = (M2C_UNK *) (*((M2C_UNK **) (((s8 *) entity) + 0x24)));
      updateCallback = &sub_08071970;
    }
  }
  else
  {
    *((M2C_UNK **) (((s8 *) childEffect) + 0x18)) = (M2C_UNK *) (*((M2C_UNK **) (((s8 *) entity) + 0x24)));
    updateCallback = &releaseEffectGroup;
  }
  *((M2C_UNK **) (((s8 *) entity) + 0x24)) = updateCallback;
  playPhaseChangeSound();
  *((s32 *) (((s8 *) childEffect) + 0x10)) = 0xA;
  *((s8 *) (((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19)) = 0;
  updateCallback = (callbackTable = (M2C_UNK *) 0x08671BD0);
  sub_080C31E8(entity + 0x18, entity + 0x22, (*((u16 *) (((s8 *) entity) + 0x7C))) + 1, *callbackTable);
}
