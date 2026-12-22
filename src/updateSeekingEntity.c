extern void applyAnimFrameEvent(void *, void *, void *, void *);
extern void setSpriteFlip(void *, s32);
extern void sub_0809E490(void *, void *);
extern void setSpriteFacingToTarget(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 getAngleFromDelta(s32, s32);
extern s32 angleWithinRange(s32, s32, s32);
extern s32 fixedPointDistance(s32, s32);
extern s32 getAngleTurnDirection(s32, s32);
extern void setPolarOffset(u8 *, s32, s32);
extern void advanceMotion(void *, s32);
extern u32 gScriptCallbackTable[];

/* Per-frame update for an entity that turns toward a target: until aligned it ramps up its speed and steers toward the target's angle; once aligned it charges, then returns to the step script. */ void updateSeekingEntity(u8 *self)
{
  u8 *gfx;
  u8 *ai;
  u8 *anim;
  u8 *state;
  u32 *lit;

  gfx = *(u8 **)(self + 0x38);
  ai = *(u8 **)(self + 0x3c);
  anim = ai + 0x34;
  state = ai + 0x48;
  applyAnimFrameEvent(gfx, anim, ai, state);
  setSpriteFlip(gfx, *(u16 *)(state + 0x2e));
  if (*(u8 *)((u8 *)(self + (*(s16 *)(self + 0x22)) * 2) + 0x19) == 0x78)
  {
    if (*(u8 *)(state + 0x0c) == 0)
    {
      sub_0809E490(ai, state);
    }
  }
  if (*(u8 *)(state + 0x0c) != 0)
  {
    *(u32 *)(state + 0x30) = *(u32 *)(state + 0x30) + 0xFFFFE000;
    if ((s32)*(u32 *)(state + 0x30) < 0)
    {
      setSpriteFacingToTarget(gfx, *(s32 *)(ai + 8));
      *(u32 *)(state + 0x30) = 0;
      *(u8 *)((u8 *)(self + (*(s16 *)(self + 0x22)) * 2) + 0x19) = 0;
      lit = gScriptCallbackTable;
      invokeScriptStep(self + 0x18, self + 0x22, *lit);
    }
  }
  else
  {
    s32 angle;
    s32 val;
    angle = getAngleFromDelta(*(s32 *)(state + 4) - *(s32 *)(ai + 0x0c),
                              *(s32 *)(ai + 0x48) - *(s32 *)(ai + 8));
    if (angleWithinRange(angle, 0x400, *(u16 *)(state + 0x2e)) != 0)
    {
      if (fixedPointDistance(*(s32 *)(ai + 0x48) - *(s32 *)(ai + 8),
                             *(s32 *)(state + 4) - *(s32 *)(ai + 0x0c)) <= 0x000FFFFF)
      {
        *(u8 *)(state + 0x0c) = 1;
      }
    }
    if (*(volatile u8 *)(state + 0x0c) == 0)
    {
      *(u32 *)(state + 0x30) = *(u32 *)(state + 0x30) + 0x2000;
      if ((s32)*(u32 *)(state + 0x30) > 0x24000)
      {
        *(u32 *)(state + 0x30) = 0x24000;
      }
      *(u16 *)(state + 0x2e) = *(u16 *)(state + 0x2e) + (getAngleTurnDirection(*(u16 *)(state + 0x2e), angle) << 9);
    }
  }
  setPolarOffset(ai, *(u16 *)(state + 0x2e), *(u32 *)(state + 0x30));
  advanceMotion(ai, 0);
}
