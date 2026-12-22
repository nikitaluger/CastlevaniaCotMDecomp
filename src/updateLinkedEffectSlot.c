extern s32 updateObjectDisplayState(void *, void *);
extern void syncSpriteToWorldPosition(void *, void *);
extern void sub_080C31E0(void *, void *);

// Linked-object positioning step: copy the linked object's work position into
// our own with a scaled X shift and a fixed Y offset; if the timed display did
// not handle the frame, install a new handler table, bump and bump back the
// script step while dispatching its action, then apply the camera offset.
/**
 * Scripted effect-slot update (continuation variant): positions the slot's work object relative to the
 * grandparent's work object (X scaled by the slot index, fixed Y lift), applies the object's display
 * state, and when the frame is not consumed installs handler table 0x08670328, advances the script
 * step, bumps that step's repeat counter and dispatches its handler; finally syncs the sprite to world
 * coordinates.
 */
void updateLinkedEffectSlot(void *entity)
{
  void *sprite;
  void *work;
  void *linkedWork;
  s32 slotIndex;
  s32 xOffset;
  sprite = *(void **)((u8 *)entity + 0x38);
  work = *(void **)((u8 *)entity + 0x3C);
  linkedWork = *(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 0x28) + 0x28) + 0x3C);
  slotIndex = *(s32 *)((u8 *)entity + 0x4C);
  xOffset = ((slotIndex * 8) - slotIndex) << 0x13;
  *(u32 *)((u8 *)work + 8) = *(u32 *)((u8 *)linkedWork + 8) + xOffset;
  *(u32 *)((u8 *)work + 0xC) = *(u32 *)((u8 *)linkedWork + 0xC) + 0x2C0000;
  if (updateObjectDisplayState(sprite, work) == 0)
  {
    *(u32 *)((u8 *)entity + 0x14) = 0x08670328;
    *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
    {
      u8 *p = (u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity);
      p[0x19] = p[0x19] + 1;
      {
        s32 stepOffset = (*(s16 *)((u8 *)entity + 0x22)) * 2;
        u8 *scriptTable = (u8 *)entity + 0x18;
        u8 stepCommand = *(scriptTable + stepOffset);
        void **handlerTable = *(void **)((u8 *)entity + 0x14);
        void *stepHandler = handlerTable[stepCommand];
        sub_080C31E0(entity, stepHandler);
      }
    }
    *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
  }
  syncSpriteToWorldPosition(entity, sprite);
}
