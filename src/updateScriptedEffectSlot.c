extern s32 updateObjectDisplayState(void *, void *);
extern void syncSpriteToWorldPosition(void *, void *);
extern void sub_080C31E0(void *, void *);
/* Positions a trail slot relative to its parent object, applies its display
 * state, and if that doesn't consume the frame switches it to the follow
 * script and runs its first step; finally refreshes the sprite coordinates. */
/**
 * Scripted effect-slot update: positions the slot's work object relative to the grandparent's work
 * object (X scaled by the slot index, fixed Y lift), applies the object's display state, and when the
 * frame is not consumed advances the script step, bumps that step's repeat counter and dispatches its
 * handler; finally syncs the sprite to world coordinates.
 */
void updateScriptedEffectSlot(void *entity)
{
  void *sprite;
  void *work;
  void *parentWork;
  s32 slotIndex;
  s32 xOffset;
  sprite = *(void **)((u8 *)entity + 0x38);
  work = *(void **)((u8 *)entity + 0x3C);
  parentWork = *(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 0x28) + 0x28) + 0x3C);
  slotIndex = *(s32 *)((u8 *)entity + 0x4C);
  xOffset = ((slotIndex * 8) - slotIndex) << 0x13;
  *(u32 *)((u8 *)work + 8) = *(u32 *)((u8 *)parentWork + 8) + xOffset;
  *(u32 *)((u8 *)work + 0xC) = *(u32 *)((u8 *)parentWork + 0xC) + 0x2C0000;
  if (updateObjectDisplayState(sprite, work) == 0)
  {
    *(u32 *)((u8 *)entity + 0x14) = 0x0867031C;
    *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
    {
      u8 *stepFlagPtr = (u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity);
      stepFlagPtr[0x19] = stepFlagPtr[0x19] + 1;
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
