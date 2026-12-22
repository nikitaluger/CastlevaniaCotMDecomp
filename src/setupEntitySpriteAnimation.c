s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 signOf(s32);
u32 scaleByRandom(u32);
s32 setSpeedTowardPlayer(void *, void *, s32);
s32 checkRoomEntryTransition(void *, s32, void *, s32);
s32 invokeScriptStep(void *, void *, s32);
extern s16 D_080CF1D2[];

/* Set up the entity's sprite state and animation; in AI mode 2, face the
 * target, pick a random animation from a table, play it, and advance the
 * current script step. */
/* Set up the entity's sprite state and animation; in AI mode 2, face the target, pick a random animation from a table, play it, and advance the current script step. */ void setupEntitySpriteAnimation(void *arg0)
{
  u8 *xPosPtr;
  void *self = arg0;
  s32 owner = *((s32 *) (((u8 *) self) + 0x38));
  int flags;
  void *ctx = *((void **) (((u8 *) self) + 0x3C));
  s32 bodyOff = (s32) (((u8 *) ctx) + 0x34);
  void *track = (void *) (((u8 *) ctx) + 0x48);
  s32 *lit;
  s32 animId;
  s32 stepOffset;
  u32 randIdx;
  s32 zero;
  setSpeedTowardPlayer(ctx, track, 0x4000);
  checkRoomEntryTransition(ctx, owner, track, 0x080CF1C8);
  executeMoveCommand(ctx, 0x16C1, 0);
  stepAnimationTrack(owner, bodyOff);
  xPosPtr = ((u8 *) ctx) + 8;
  setSpriteFlipForDirection(owner, *((s32 *) (((u8 *) ctx) + 0x10)));
  if ((*((u8 *) (((u8 *) track) + 4))) == 2)
  {
    if (signOf(*((s32 *) xPosPtr)) == 1)
    {
      *((u16 *) (((u8 *) owner) + 2)) = (flags = 0x10 | (*((u16 *) (((u8 *) owner) + 2))));
    }
    else
    {
      *((u16 *) (((u8 *) owner) + 2)) &= 0xFFEF;
    }
    randIdx = scaleByRandom(3);
    zero = 0;
    *((u8 *) (((u8 *) track) + 0xC)) = (u8) randIdx;
    animId = D_080CF1D2[*((u8 *) (((u8 *) track) + 0xC))];
    setObjectAnimationFrame(owner, bodyOff, animId, 0);
    stepOffset = ((*((s16 *) (((u8 *) self) + 0x22))) * 2) + ((s32) self);
    *((u8 *) (stepOffset + 0x19)) = zero;
    lit = (s32 *) 0x08671BB0;
    invokeScriptStep((void *) (((u8 *) self) + 0x18), (void *) (((u8 *) self) + 0x22), *lit);
  }
}
