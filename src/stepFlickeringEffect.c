extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern s16 remainderU8(s32, s32);
/**
 * Flicker-effect step: advances a 3-state phase at random, sets the effect's x to its base x plus a
 * phase-dependent offset (-0x500000, 0 or +0x500000) and random jitter, then sets y to base y plus
 * random jitter.
 */
void stepFlickeringEffect(void *actor)
{
  u8 *self = (u8 *) actor;
  u8 *workState = *((u8 **) (self + 0x3C));
  u8 *motion = workState;
  s32 xJitter;
  s32 yJitter;
  u8 *motionRef;
  s32 targetX;
  motion += 0x48;
  *((s16 *) (motion + 0x10)) = remainderU8((scaleByRandom(2) + (*((s16 *) (motion + 0x10)))) + 1, 3);
  xJitter = randomSignedOffset(0x80 << 14);
  yJitter = randomSignedOffset(0x80 << 13);
  motionRef = motion;
  switch (*((s16 *) (motion + 0x10)))
  {
    case 0:
      targetX = *((s32 *) (workState + 0x48));
      targetX = targetX + xJitter;
      break;

    case 1:
      targetX = (*((s32 *) (workState + 0x48))) + 0xFFB00000;
      targetX = targetX - xJitter;
      break;

    case 2:
      targetX = (*((s32 *) (workState + 0x48))) + (0xA0 << 15);
      targetX = targetX + xJitter;
      break;

    default:
      goto done;

  }

  *((s32 *) (motionRef + 0x08)) = targetX;
  done:
  *((s32 *) (motionRef + 0x0C)) = (*((s32 *) (motionRef + 0x04))) + yJitter;

}
