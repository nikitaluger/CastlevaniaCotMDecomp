extern void *spawnEffect1A8(void *, s32, s32, s32, u16, u8);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;
/**
 * Script step that spawns a fan of seven kind-0x1A8 child objects around this actor (kind 2 for the
 * first, 1 for the middle ones, 0 for the last), stores them in the work struct, clears the step byte
 * and advances the script.
 */
void spawnObjectFanStep(void *parent)
{
  int zeroValue;
  u8 *children;
  u8 *entity = (u8 *) parent;
  u32 index;
  void **childSlot;
  u32 indexValue;
  void **unusedPtr;
  void *work;
  zeroValue = 0x22 * 0;
  work = *((void **) (entity + 0x3C));
  children = ((u8 *) work) + 0x48;
  index = 0;
  childSlot = (void **) children;
  ;
  do
  {
    s32 spawnKind = 2;
    indexValue = index;
    if (indexValue != 0)
    {
      s32 kindDiff = 6 ^ indexValue;
      spawnKind = ((u32) ((-kindDiff) | kindDiff)) >> 31;
    }
    {
      void *child = spawnEffect1A8(entity, spawnKind, *((s32 *) (entity + 0x4C)), *((s32 *) (entity + 0x5C)), (u16) (*((s32 *) (entity + 0x6C))), (u8) indexValue);
      *(childSlot++) = child;
      *(((u8 *) child) + 0x90) = 0;
    }
    index++;
  }
  while (index <= 6);
  {
    s16 stepIndex = *((s16 *) (entity + 0x22));
    s32 clearValue = zeroValue;
    *((u8 *) ((entity + (stepIndex * 2)) + 0x19)) = (u8) clearValue;
  }
  {
    s32 *callbackTable = &gScriptCallbackTable;
    invokeScriptStep(entity + 0x18, entity + 0x22, *callbackTable);
  }
}
