extern s32 updateObjectDisplayState(void *, void *);
extern void syncSpriteToWorldPosition(void *, void *);
extern void setSpriteFlipForDirection(void *, s8);

extern s32 D_086706B0[];

/* If the display state didn't handle this frame, dispatch the current script
 * step; then, when the work flag is set, offset the entity from its parent and
 * set its facing direction. */
/* If the display state didn't handle this frame, dispatch the current script step; then, when the work flag is set, offset the entity from its parent and set its facing direction. */ void handleAttachedObjectDisplay(void *script)
{
  void *work;
  void *entity;
  void *parent;
  void *parentEntity;
  void *parentState;
  s32 stepIdx;

  work = *((void **)((s8 *)script + 0x38));
  entity = *((void **)((s8 *)script + 0x3C));
  parent = *((void **)((s8 *)script + 0x28));
  parentEntity = *((void **)((s8 *)parent + 0x3C));
  parentState = *((void **)((s8 *)parent + 0x4C));
  if (updateObjectDisplayState(work, entity) == 0)
  {
    s32 byteOffset;
    u8 *scriptData;
    u8 handlerIndex;
    void (**handlers)(void *);

    *((void **)((s8 *)script + 0x14)) = (void *)0x086706B0;
    *((u16 *)((s8 *)script + 0x22)) = *((u16 *)((s8 *)script + 0x22)) + 1;
    stepIdx = (s16)*((s16 *)((s8 *)script + 0x22));
    *((u8 *)((s8 *)script + stepIdx * 2 + 0x19)) = *((u8 *)((s8 *)script + stepIdx * 2 + 0x19)) + 1;
    stepIdx = (s16)*((s16 *)((s8 *)script + 0x22));
    byteOffset = stepIdx * 2;
    scriptData = (u8 *)script;
    scriptData = scriptData + 0x18;
    handlerIndex = scriptData[byteOffset];
    handlers = *((void (***)(void *))((s8 *)script + 0x14));
    handlers[handlerIndex](script);
    *((u16 *)((s8 *)script + 0x22)) = *((u16 *)((s8 *)script + 0x22)) - 1;
  }
  if (*((u8 *)((s8 *)work + 0x2A)) & 0x40)
  {
    s8 direction = *((s8 *)((s8 *)parentState + 0x35));
    *((s32 *)((s8 *)entity + 0x08)) = *((s32 *)((s8 *)parentEntity + 0x08)) + (direction * 0xE0000);
    *((s32 *)((s8 *)entity + 0x0C)) = *((s32 *)((s8 *)parentEntity + 0x0C)) + 0xFFEB0000;
    setSpriteFlipForDirection(work, *((s8 *)((s8 *)parentState + 0x35)));
  }
  syncSpriteToWorldPosition(script, work);
}
