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

void sub_080AA4D0(u8 *behav)
{
  u8 *target;
  u8 *owner;
  u32 *cmdParam;
  u8 *entry;
  s32 scriptIdx;
  s32 scriptOff;
  u8 *idxPtr;
  u32 x;

  target = *(u8 **)(behav + 0x38);
  owner = *(u8 **)(behav + 0x3c);
  x = *(u32 *)(owner + 8) + 0x001FFFFF;
  if ((x > 0x023FFFFE) ||
      ((s32) *((u32 *) (owner + 0xc)) <= (s32) 0xFFE00000) ||
      ((s32) *((u32 *) (owner + 0xc)) > 0x021FFFFF))
  {
    sub_080C31E0(behav, *(void **)(behav + 0x24));
    return;
  }
  if (hitTestEntities(*(void **)(owner + 0x28)) != 0)
  {
    *(u16 *)owner = orAnimFlag(owner);
  }
  if (*(u16 *)(*(void **)(owner + 0x28) + 0x14) & 1)
  {
    *(u16 *)owner = orAnimFlag(owner);
  }
  if (*(u16 *)owner & 1)
  {
    entry = (u8 *)((u32)(*(s16 *)(behav + 0x22)) * 2 + (u32)behav);
    if (*(u8 *)(entry + 0x1A) != 1)
    {
      *(u8 *)(entry + 0x1B) = 0;
      cmdParam = gScriptEventCallbackTable;
      sub_080C31E8(behav + 0x18, behav + 0x22, 1, *cmdParam);
    }
  }
  if (updateObjectDisplayState(target, owner) == 0)
  {
    u32 callback;
    u8 *stepByte;
    u8 stepId;
    *(u32 *)(behav + 0x14) = 0x086700D0;
    *(u16 *)(behav + 0x22) += 1;
    idxPtr = behav + 0x22;
    ((u8 *)(behav + (*(s16 *)idxPtr) * 2))[0x19]++;
    scriptIdx = *(s16 *)idxPtr;
    scriptOff = scriptIdx << 1;
    stepByte = (u8 *)behav + 0x18;
    stepByte = stepByte + scriptOff;
    stepId = *stepByte;
    callback = *(u32 *)(behav + 0x14);
    callback = *(u32 *)(callback + stepId * 4);
    sub_080C31E0(behav, (void *)callback);
    *(u16 *)idxPtr -= 1;
  }
  syncSpriteToWorldPosition(behav, target);
}
