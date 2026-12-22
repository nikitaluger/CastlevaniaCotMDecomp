s32 stepAnimationTrack(void *, void *, void *, void *);

/* Advances the steering state: on certain heading transitions it nudges the
 * work velocity by +/-1.0 fixed point, records the new heading and reports the
 * 6/0x12 transition to the caller. */
/**
 * Advances steering animation and adjusts the work X velocity by +/-1.0 fixed-point on selected
 * heading transitions, recording the new heading and returning whether a 6/0x12 transition occurred.
 */
s32 updateSteeringVelocityOnHeadingChange(void *sprite, void *animState, void *work, void *steerState)
{
  u16 *sprite16 = (u16 *)sprite;
  u32 *work32 = (u32 *)work;
  u16 *steer16 = (u16 *)steerState;
  s32 transitioned = 0;

  stepAnimationTrack(sprite, animState, work, steerState);

  if (steer16[1] == sprite16[0x14])
    goto end;

  if (sprite16[0x14] == 0 || sprite16[0x14] == 0x0B || sprite16[0x14] == 0 || sprite16[0x14] == 0x0B)
    goto add;

  if (sprite16[0x14] == 6 || sprite16[0x14] == 0x12 || sprite16[0x14] == 6 || sprite16[0x14] == 0x12)
  {
    work32[3] += 0xFFFF0000;
    transitioned = 1;
    goto store;
  }

  if (sprite16[0x14] == 3)
  {
    if (steer16[1] == 0)
      work32[3] += 0xFFFF0000;
    if (steer16[1] != 6)
      goto store;
    goto add;
  }
  else if (sprite16[0x14] == 0x0F)
  {
    if (steer16[1] == 0x0B)
      work32[3] += 0xFFFF0000;
    if (steer16[1] == 0x12)
      goto add;
  }
  goto store;

add:
  work32[3] += 0x10000;
store:
  steer16[1] = sprite16[0x14];
end:
  return transitioned;
}
