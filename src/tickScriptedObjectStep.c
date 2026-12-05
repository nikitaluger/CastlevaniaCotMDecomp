extern void syncSpriteToWorldPosition(void *, void *);
extern s32 updateObjectDisplayState(void *, void *);
extern s32 hitTestEntities(void *);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gScriptEventCallbackTable[];

inline int orAnimFlag(u8 *state)
{
  return (*((u16 *) state)) | 1;
}

/* Ticks one scripted object's current step: bail when the object is off-screen, record hits on its collision target, run the hit step's callback, advance the step and invoke its handler while the display is inactive, then sync the sprite to the object. */ void tickScriptedObjectStep(u8 *behav)
{
  u8 *sprite;
  u8 *work;
  u32 *eventCb;
  u8 *stepAddr;
  s32 newStepIndex;
  s32 stepOffset;
  u8 *indexPtr;
  u32 worldX;

  sprite = *(u8 **)(behav + 0x38);
  work = *(u8 **)(behav + 0x3c);
  worldX = *(u32 *)(work + 8) + 0x001FFFFF;
  if ((worldX > 0x023FFFFE) ||
      ((s32) *((u32 *) (work + 0xc)) <= (s32) 0xFFE00000) ||
      ((s32) *((u32 *) (work + 0xc)) > 0x021FFFFF))
  {
    sub_080C31E0(behav, *(void **)(behav + 0x24));
    return;
  }
  if (hitTestEntities(*(void **)(work + 0x28)) != 0)
  {
    *(u16 *)work = orAnimFlag(work);
  }
  if (*(u16 *)(*(void **)(work + 0x28) + 0x14) & 1)
  {
    *(u16 *)work = orAnimFlag(work);
  }
  if (*(u16 *)work & 1)
  {
    stepAddr = (u8 *)((u32)(*(s16 *)(behav + 0x22)) * 2 + (u32)behav);
    if (*(u8 *)(stepAddr + 0x1A) != 1)
    {
      *(u8 *)(stepAddr + 0x1B) = 0;
      eventCb = gScriptEventCallbackTable;
      sub_080C31E8(behav + 0x18, behav + 0x22, 1, *eventCb);
    }
  }
  if (updateObjectDisplayState(sprite, work) == 0)
  {
    u32 handler;
    u8 *stepEntry;
    u8 opcode;
    *(u32 *)(behav + 0x14) = 0x086700D0;
    *(u16 *)(behav + 0x22) += 1;
    indexPtr = behav + 0x22;
    ((u8 *)(behav + (*(s16 *)indexPtr) * 2))[0x19]++;
    newStepIndex = *(s16 *)indexPtr;
    stepOffset = newStepIndex << 1;
    stepEntry = (u8 *)behav + 0x18;
    stepEntry = stepEntry + stepOffset;
    opcode = *stepEntry;
    handler = *(u32 *)(behav + 0x14);
    handler = *(u32 *)(handler + opcode * 4);
    sub_080C31E0(behav, (void *)handler);
    *(u16 *)indexPtr -= 1;
  }
  syncSpriteToWorldPosition(behav, sprite);
}
