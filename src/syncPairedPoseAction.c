/* Entity action: copies the paired object's coordinates and a target flag, picks
 * an animation from a per-entity id table, and triggers an attack or a message
 * depending on the entity's mode. */
extern void forceAnimationFrame(void *, void *, s32, s32);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void advanceAnimTrack(void *, void *);
extern void copyPoseAttrs(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
inline u8 *inline_fn(u8 *arg0)
{
  return arg0 - 4;
}

/* Syncs a paired entity's pose to this entity: copies position, mirrors the flip flag, selects a pose slot from the animation id, and fires a frame or script callback on animation events. */ void syncPairedPoseAction(void *entity)
{
  u8 *self = entity;
  s32 poseSlot = 0;
  u8 *sprite = *((u8 **) (self + 0x38));
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *animTrack = work + 0x34;
  u8 *pairedWork = *((u8 **) ((*((u8 **) (self + 0x28))) + 0x3C));
  u16 spriteFlags;
  s32 animId;
  s32 entryIdx;
  u8 *entry;
  u32 *tablePtr;
  u8 *tableBase;
  advanceAnimTrack(sprite, animTrack);
  *((u32 *) (work + 8)) = *((u32 *) (pairedWork + 8));
  *((u32 *) (work + 0xC)) = *((u32 *) (pairedWork + 0xC));
  *((u16 *) (sprite + 2)) = (spriteFlags = (*((u16 *) (sprite + 2))) & 0xFFEF);
  *((u16 *) (sprite + 2)) = spriteFlags | ((*((u16 *) ((*((u8 **) ((*((u8 **) (self + 0x28))) + 0x38))) + 2))) & 0x10);
  tablePtr = *((u32 **) (animTrack + 8));
  entryIdx = (*((s16 *) (animTrack + 0xE))) + (*((u8 *) (animTrack + 1)));
  tableBase = (u8 *) (*tablePtr);
  entry = inline_fn(tableBase + (entryIdx * 4));
  animId = *((u16 *) (entry + 2));
  switch (animId)
  {
    case 0x55:
      poseSlot = 1;
      break;

    case 0x56:
      poseSlot = 2;
      break;

    case 0x57:
      poseSlot = 3;
      break;

  }

  copyPoseAttrs(*((void **) (work + 0x28)), (void *) (0x08102CD4 + (poseSlot << 3)));
  if ((*((u8 *) (self + 0x4C))) != 0)
  {
    if ((*((u8 *) (animTrack + 0))) & 2)
    {
      forceAnimationFrame(sprite, animTrack, 0x6C, 1);
    }
  }
  if ((*((u8 *) (self + 0x4C))) == 0)
  {
    setObjectAnimation(sprite, animTrack, 0x6A, 0);
    if ((*((u8 *) (animTrack + 0))) & 2)
    {
      u8 *callbackArg;
      *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = 0;
      {
        s32 *callbackTable = (s32 *) 0x08671BC0;
        callbackArg = self + 0x18;
        invokeScriptStep(callbackArg, self + 0x22, *callbackTable);
      }
    }
  }
}
