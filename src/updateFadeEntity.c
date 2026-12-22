typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
M2C_UNK sub_080C31E0(void *, s32);
M2C_UNK invokeScriptStep(void *, void *, s32);
inline s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

/* Oscillate the two counters at +0x3C/+0x4C, clamping them when they run out
 * of range, then publish the pair to a global word. When the primary counter
 * reaches zero, run scripts on the object list at +0x30, clear the current
 * script step's action byte and advance the script. */
/**
 * Updates a scripted effect entity's crossfade: the down-counter at +0x3C falls by 2 while the
 * up-counter at +0x4C rises by 2, clamped to 0 and 0x10, and the pair is published to the crossfade
 * graphics state. When the down-counter reaches zero it runs the entity's child-node callbacks, clears
 * the current script step's action byte and dispatches the next script step through
 * gScriptCallbackTable.
 */
void updateFadeEntity(void *entity)
{
  s32 fadeUp;
  s32 fadeDown;
  s32 nextDown;
  s32 currentDown;
  s8 *downPtr;
  void *node;
  fadeDown = *((s32 *) (inline_fn(entity) + 0x3C));
  downPtr = inline_fn(entity) + 0x3C;
  if ((fadeDown != 0) && (((nextDown = fadeDown - 2, *((s32 *) downPtr) = nextDown, fadeUp = (*((s32 *) (inline_fn(entity) + 0x4C))) + 2, *((s32 *) (((s8 *) entity) + 0x4C)) = fadeUp, nextDown < 0)) || (fadeUp > 0x10)))
  {
    *((s32 *) (inline_fn(entity) + 0x3C)) = 0;
    *((s32 *) (inline_fn(entity) + 0x4C)) = 0x10;
  }
  currentDown = *((s32 *) (((s8 *) entity) + 0x3C));
  *((s16 *) (inline_fn((void *) 0x03000830) + 6)) = (s16) (((*((s32 *) (inline_fn(entity) + 0x4C))) << 8) | (*((s32 *) (((s8 *) entity) + 0x3C))));
  if ((*((s32 *) (((s8 *) entity) + 0x3C))) == 0)
  {
    node = *((void **) (inline_fn(entity) + 0x30));
    if (node != NULL)
    {
      do
      {
        sub_080C31E0(node, *((s32 *) (inline_fn(node) + 0x24)));
        node = *((void **) (inline_fn(node) + 0x2C));
      }
      while (node != NULL);
    }
    *((s8 *) (((s8 *) (((*((s16 *) (inline_fn(entity) + 0x22))) * 2) + entity)) + 0x19)) = 0;
    invokeScriptStep(entity + 0x18, entity + 0x22, *((s32 *) 0x08671BB0));
  }
}
