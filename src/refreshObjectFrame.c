s32 spawnSceneObjectTableEntries(void *arg0);

/**
 * Per-frame update of an object's animation state: when the state byte at
 * +0x35 and the frame byte at +0x29 differ, re-spawn the object's table
 * entries (which propagates the state to its children). Then tick the frame
 * timer at +0x28 and, once it expires (or the mode byte at +0x27 says so),
 * look up the current frame-table entry: a terminator (0xFF) either ends the
 * animation or holds the current frame, otherwise the entry index is
 * published as the frame/direction byte at +0x25, and the next timer value is
 * reloaded from the spawn routine's return.
 */
void refreshObjectFrame(void *object)
{
  u8 __repair_narrow_0;
  u8 *obj;
  s8 *statePtr;
  s8 *framePtr;
  s32 state;
  s32 frame;
  s32 diff;
  u8 *timerPtr;
  u32 changed;
  u8 *modePtr;
  s32 timer;
  u8 frameIndex;
  u32 entryAddr;
  obj = (u8 *) object;
  statePtr = (s8 *) (obj + 0x35);
  framePtr = (s8 *) (obj + 0x29);
  state = *statePtr;
  frame = *framePtr;
  diff = state ^ frame;
  changed = ((u32) ((0 - diff) | diff)) >> 0x1F;
  modePtr = obj + 0x27;
  if (((*modePtr) == 2) || ((timerPtr = obj + 0x28, timer = (*timerPtr) - 1, *timerPtr = (u8) timer, ((u8) timer) != 0)))
  {
    do
    {
      if (changed != 0)
      {
        spawnSceneObjectTableEntries(object);
      }
    }
    while (0);
  }
  else
  {
    frameIndex = obj[0x26];
    {
      u32 tableBase = (u32) (*((s32 *) (obj + 0x20)));
      u32 entryOffset = frameIndex << 4;
      entryAddr = entryOffset + tableBase;
    }
    if ((*((u8 *) entryAddr)) == 0xFF)
    {
      if ((*modePtr) == 0)
      {
        if (changed != 0)
        {
          spawnSceneObjectTableEntries(object);
        }
        *modePtr = 2;
        return;
      }
      __repair_narrow_0 = (u8) timer;
      obj[0x25] = __repair_narrow_0;
    }
    else
    {
      obj[0x25] = frameIndex;
    }
    *timerPtr = (u8) spawnSceneObjectTableEntries(object);
  }
}
