s32 advanceMotion(void *, s32);
s32 sub_080B3158(void *);
s32 invokeScriptStep(void *, void *, s32);

/* Advance the entity's work state with zero acceleration, bounce its velocity
 * when it reaches the level bounds, then, when no blocking entity remains,
 * reset the script step and dispatch the next handler. */
/**
 * Script-step callback for a bouncing object: advances its motion, reverses vertical velocity at the
 * lower and upper level bounds, and, once no blocking child entity remains, resets the script step and
 * dispatches the next handler.
 */
void updateBounceMotionScriptStep(void *entity)
{
  s32 *callbackTable;
  s32 bounceVelocity;
  void *motion;

  motion = *((void **) (((s8 *) entity) + 0x3C));
  advanceMotion(motion, 0);
  if ((((s32)(*((s32 *) (((s8 *) motion) + 0x14)))) < 0) && (((s32)(*((s32 *) (((s8 *) motion) + 0xC)))) <= 0x0137FFFF))
  {
    bounceVelocity = 0x8000;
    goto setVelocity;
  }
  if ((((s32)(*((s32 *) (((s8 *) motion) + 0x14)))) > 0) && (((s32)(*((s32 *) (((s8 *) motion) + 0xC)))) > 0x01A00000))
  {
    bounceVelocity = -0x8000;
    setVelocity:
    *((s32 *) (((s8 *) motion) + 0x14)) = bounceVelocity;
  }
  if (sub_080B3158(entity) != 0)
  {
    *(((s8 *) (((*((s16 *) (((s8 *) entity) + 0x22))) * 2) + entity)) + 0x19) = 0;
    callbackTable = (s32 *) 0x08671BB0;
    invokeScriptStep(entity + 0x18, entity + 0x22, *callbackTable);
  }
}
