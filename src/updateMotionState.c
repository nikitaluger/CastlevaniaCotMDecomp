struct SpriteState
{
  u8 flags0;
  u8 flags1;
};
struct Motion
{
  u16 flags;
  u8 pad2[0x1A];
  s16 timer;
  s16 age;
  u8 pad20[8];
  struct SpriteState *sprite;
};
struct S_02025FF0
{
  u8 _0[0x1870];
  void *currentEntity;
  u8 _1[0x189C - 0x1874];
  u32 globalFlags;
};
extern struct S_02025FF0 gMainWorkspace;
s32 effectGfxAvailable(s16);
void expireMotionClearFlag4(struct Motion *);
void expireMotionClearFlag8(struct Motion *);

/* Applies a motion state's sprite-attribute overrides and advances its timer,
 * then folds the state's mode bits into the motion flags. */
/* Applies a motion state's sprite-attribute overrides and advances its timer, then folds the state's mode bits into the motion flags. Returns 1 when the motion state was processed, 0 when skipped. */ s32 updateMotionState(void *entity, u16 *attrFlags, struct Motion *motion)
{
  struct Motion *entMotion = *((struct Motion **) (((u8 *) entity) + 0x3C));
  if (entity == gMainWorkspace.currentEntity)
  {
    return 0;
  }
  {
    u16 flags;
    if (entMotion->flags & 0xC)
    {
      if (entMotion->flags & 4)
      {
        if ((entMotion->age > 0x3C) || (!(gMainWorkspace.globalFlags & 2)))
        {
          *attrFlags = ((*attrFlags) & 0x0FFF) | 0xD000;
        }
      }
      else
        if ((entMotion->age > 0x3C) || (!(gMainWorkspace.globalFlags & 2)))
      {
        *attrFlags = ((*attrFlags) & 0x0FFF) | 0xC000;
      }
      if (motion->sprite != NULL)
      {
        motion->sprite->flags1 &= 0xFE;
      }
    }
 do { do { if (!(entMotion->flags & 1)) { if (effectGfxAvailable(entMotion->timer) == 1) { goto final; } if (!(entMotion->flags & 0xC)) { return 0; } if (entMotion->flags & 4) { expireMotionClearFlag4(motion); } else { expireMotionClearFlag8(motion); } final: { int newFlags = motion->flags & 0xFFF3; motion->flags = newFlags; motion->flags = (entMotion->flags & 0xC) | newFlags; } return 1; } } while (0); } while (0);
  }
  return 0;
}
