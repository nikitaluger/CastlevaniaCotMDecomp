extern s32 updateObjectDisplayState(s32, u16 *);
extern void freeMotionTracker();

/* Applies an object's timed display state to its sprite attributes; while the
 * state is active it also clears two sprite-link flags and drops its effects. */
/**
 * Applies an object's timed display state to its sprite attributes. While the state is active (flag
 * bits 0xC set) it clears bit 0 of two linked sprite entries and, once the display update succeeds,
 * frees and clears the state's two motion trackers. Returns the display update's result (or 1 when the
 * active path was handled).
 */
s32 applyDisplayState(void *object, s32 spriteAttrs)
{
  u16 *stateFlags;
  s32 activeFlags;
  void *linkB;
  void *linkA;
  void *stateBase;
  stateFlags = *((u16 **) (((s8 *) object) + 0x3C));
  stateBase = stateFlags;
  stateBase = stateBase + 0x48;
  if (0xC & (*stateFlags))
  {
    linkA = *((void **) (((s8 *) stateBase) + 0x20));
    *((u8 *) (((s8 *) linkA) + 1)) = (u8) (0xFE & (*((u8 *) (((s8 *) linkA) + 1))));
    linkB = *((void **) (((s8 *) stateBase) + 0x24));
    activeFlags = 0;
    *((u8 *) (((s8 *) linkB) + 1)) = (u8) (0xFE & (*((u8 *) (((s8 *) linkB) + 1))));
    if (updateObjectDisplayState(spriteAttrs, stateFlags) == 0)
    {
      return activeFlags;
    }
    activeFlags = 0xC & (*stateFlags);
    if (activeFlags == 0)
    {
      if ((*((s32 *) (((s8 *) stateBase) + 0x28))) != 0)
      {
        freeMotionTracker();
        *((s32 *) (((s8 *) stateBase) + 0x28)) = activeFlags;
      }
      if ((*((s32 *) (((s8 *) stateBase) + 0x2C))) != 0)
      {
        freeMotionTracker();
        *((s32 *) (((s8 *) stateBase) + 0x2C)) = activeFlags;
      }
    }
    return 1;
  }
  return updateObjectDisplayState(spriteAttrs, stateFlags);
}
