void setAnimationFrame(void *, void *, s32, s32);
s32 findFloorOffset(void *, s32, s32);
void *spawnResultObject(s32, s32);
void invokeScriptStep(void *, void *, s32);

/** Script step: spawns a result object on each side of the script position
 *  (X +/- 0x11), snapping each Y to the floor, then resets the current step's
 *  index byte and advances the script. */
void spawnMirroredResultObjects(void *entity)
{
  u8 *obj = (u8 *) entity;
  void *sprite = *((void **) (obj + 0x38));
  void *scriptState = *((void **) (obj + 0x3C));
  u32 spawnX;
  s32 floorOffset;
  s32 spawnY;
  u32 *callbackTable;
  setAnimationFrame(sprite, ((u8 *) scriptState) + 0x34, 5, 0);
  spawnX = (*((s32 *) (scriptState + 0x08))) + 0x110000;
  floorOffset = findFloorOffset((void *) spawnX, *((s32 *) (scriptState + 0x0C)), 0x11);
  if (floorOffset <= 0x7FFFFF)
  {
    spawnY = (*((s32 *) (scriptState + 0x0C))) + floorOffset;
    spawnResultObject((s32) spawnX, spawnY);
  }
  spawnX = (*((s32 *) (scriptState + 0x08))) + 0xFFEF0000;
  floorOffset = findFloorOffset((void *) spawnX, *((s32 *) (scriptState + 0x0C)), 0x11);
  if (floorOffset <= 0x7FFFFF)
  {
    spawnY = (*((s32 *) (scriptState + 0x0C))) + floorOffset;
    spawnResultObject((s32) spawnX, spawnY);
  }
  {
    u8 *indexedSelf;
    s32 indexOffset;
    indexOffset = *(s16 *)(obj + 0x22) * 2;
    indexedSelf = (u8 *)((u32)indexOffset + (u32)obj);
    *(u8 *)(indexedSelf + 0x19) = 0;
  }
  callbackTable = (u32 *) 0x08671BB0;
  invokeScriptStep(obj + 0x18, obj + 0x22, *callbackTable);
}
