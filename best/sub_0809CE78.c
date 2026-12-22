#define STATE ((u8)(*(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19)))
extern void playSoundPeriodically(s32, void *, s32);
extern s32 getAngleFromDelta(s32, s32);
extern s32 angleWithinRange(char, s32, s32);
extern void setPolarOffset(void *, u16, s32);
extern void advanceMotion(void *, s32);
extern void setSpriteFacingToTarget(s32, s32);
extern void advanceAnimScript(s32, void *, void *, void *);
extern void sub_080A0204(s32, s32);
extern s32 sub_080A0274(s32);
extern s32 sub_080A02AC(void);
extern void invokeScriptStep(void *, void *, void *);
extern u32 D_08671BB0;
struct AimGameState
{
  u8 _0[0x3C];
  u16 mode;
  u8 _3E[0x174C - 0x3E];
  s32 targetX;
};
extern struct AimGameState gMainWorkspace;
void sub_0809CE78(u8 *entity)
{
  u8 __repair_narrow_0;
  u8 *gfx;
  u8 *body;
  u8 *bodyData;
  u8 *motion;
  s32 angle;
  s32 remaining;
  u32 *cb;
  gfx = *((u8 **) (entity + 0x38));
  body = *((u8 **) (entity + 0x3C));
  bodyData = body + 0x34;
  motion = body + 0x48;
  playSoundPeriodically(0x16B, body + 0x8C, 0xF);
  *((u16 *) (motion + 0x2E)) = (*((u16 *) (motion + 0x2E))) + 0x100;
  angle = getAngleFromDelta(0x01000000 - (*((s32 *) (body + 0xC))), gMainWorkspace.targetX - (*((s32 *) (body + 8))));
  if ((*((s32 *) (motion + 0x30))) <= 0xFFFF)
  {
    s32 remaining_1;
    remaining_1 = (*((s32 *) (motion + 0x30))) + 0x800;
    *((s32 *) (motion + 0x30)) = remaining_1;
  }
  else
  {
    s32 inRange = angleWithinRange(angle, 0x2000, *((u16 *) (motion + 0x2E)));
    if (inRange != 0)
    {
      s32 remaining_3;
      remaining_3 = 0x20000;
      *((s32 *) (motion + 0x30)) = remaining_3;
    }
    else
    {
      s32 remaining_2;
      remaining_2 = 0x10000;
      *((s32 *) (motion + 0x30)) = remaining_2;
    }
  }
  
  setPolarOffset(body, *((u16 *) (motion + 0x2E)), *((volatile s32 *) (motion + 0x30)));
  advanceMotion(body, 0);
  advanceAnimScript((s32) gfx, bodyData, body, motion);
  setSpriteFacingToTarget((s32) gfx, *((s32 *) (body + 8)));
  if ((*((u8 *) (motion + 0x10))) == 0)
  {
    s32 v = *((u8 *) (motion + 0x11));
    if (v == 0)
    {
      goto L2;
    }
    v = v - 1;
    __repair_narrow_0 = (u8) v;
    *((u8 *) (motion + 0x11)) = __repair_narrow_0;
    v = (u8) v;
    if (v != 0)
    {
      goto L2;
    }
    sub_080A0204(*((s32 *) (motion + 0x24)), 1);
    *((u8 *) (motion + 0x10)) = 1;
    *((u16 *) (motion + 0x12)) = (u16) v;
    goto L2;
  }
  *((u16 *) (motion + 0x12)) = (u16) ((*((u16 *) (motion + 0x12))) + 1);
  if (((u16) ((*((u16 *) (motion + 0x12))) + 1)) == 0x78)
  {
    sub_080A0204(*((s32 *) (motion + 0x24)), 2);
  }
  if ((*((u16 *) (motion + 0x12))) == 0x96)
  {
    sub_080A0204(*((s32 *) (motion + 0x24)), 3);
  }
  if (sub_080A0274(*((s32 *) (motion + 0x24))) != 0)
  {
    goto L2;
  }
  *((u32 *) (motion + 0x34)) = (*((u32 *) (motion + 0x34))) + 1;
  {
    u8 z = 0;
    *((u8 *) (motion + 0x10)) = z;
  }
  *((u16 *) (motion + 0x12)) = 0;
  *((u8 *) (motion + 0x11)) = 0xB4;
  L2:
  if ((*((u32 *) (motion + 0x34))) == 2)
  {
    s32 res;
    *((u32 *) (motion + 0x34)) = 0;
    res = sub_080A02AC();
    if (res == 0)
    {
      STATE = 0;
      cb = &D_08671BB0;
      invokeScriptStep(entity + 0x18, entity + 0x22, (void *) (*cb));
      return;
    }
  }

  if ((*((u8 *) (motion + 0x10))) != 0)
  {
    *((u8 *) (motion + 0x40)) = 0;
  }
  else
  {
    *((u8 *) (motion + 0x40)) = 1;
  }
}

