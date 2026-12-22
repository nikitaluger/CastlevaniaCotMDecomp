extern void spawnStepEffect(void *actor, void *sprite, void *work);
extern s32 updateSteeringVelocityOnHeadingChange(void *sprite, void *animState, void *work, void *steer);
extern void setAnimationFrame(void *sprite, void *animState, s16 animIndex, s32 arg);
extern void invokeScriptStep(void *scriptData, void *scriptIndex, s32 callback);
extern s32 gScriptCallbackTable[];
extern s16 gProjectileEffectIds[];

/* Spawns a child effect when the trigger is clear, advances the actor's animation,
 * and on a flagged transition with an advanced script step sets the trigger's
 * animation, nudges the actor down a pixel and fires the script callback. */
/* Spawns a child effect when the trigger is clear, advances the actor's animation, and on a flagged transition with an advanced script step sets the trigger's animation, nudges the actor down a pixel and fires the script callback. */ void spawnProjectileEffect(void *arg0)
{
  u8 *self = (u8 *) arg0;
  u8 *sprite = *((u8 **) (self + 0x38));
  u8 *work = *((u8 **) (self + 0x3C));
  void *animState = work + 0x34;
  u8 *steer = work + 0x48;
  u8 *trigger = self + 0x4C;
  if ((*((u8 *) trigger)) == 0)
  {
    spawnStepEffect(self, sprite, work);
  }
  if (updateSteeringVelocityOnHeadingChange(sprite, animState, work, steer) != 0)
  {
 do { } while (0);
    if ((*((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19))) > 0x78)
    {
      s16 animIndex = gProjectileEffectIds[*((u8 *) trigger)];
      setAnimationFrame(sprite, animState, animIndex, 0);
      *((s32 *) (work + 0x0C)) += 0x00010000;
      *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = 0;
      {
        s32 *callbacks = gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *callbacks);
      }
    }
  }
}
