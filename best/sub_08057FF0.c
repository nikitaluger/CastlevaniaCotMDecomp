extern void setAnimationFrame(s32, void *, u16, u8);
extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern s32 sub_08013D38(s32);
extern void *createEffectObject(s32, s32, s32, s32, u16, u16);
void sub_08057FF0(u8 *entity)
{
  u8 *anim;
  u8 *actor;
  u8 *actorTarget;
  u8 *actorEx;
  short upd1;
  u8 * volatile exSave;
  u8 *basePtr;
  u8 * volatile baseSave;
  u8 *p0;
  u8 *p1;
  u8 *p2;
  s32 animState;
  s32 actorState;
  s32 exState;
  s32 limit1;
  s32 limit2;
  s32 limit3;
  s32 rnd;
  s32 rnd_1;
  s32 switchVal;
  s32 a;
  s32 b;
  s32 c;
  s32 c_arm;
  s32 x;
  s32 y;
  anim = *((u8 **) (entity + 0x38));
  actor = *((u8 **) (entity + 0x3C));
  actorTarget = actor + 0x34;
  actorEx = actor + 0x48;
  exSave = actorEx;
  p0 = entity + 0x38;
  p1 = entity + 0x3C;
  p2 = actor + 8;
  setAnimationFrame((s32) anim, actorTarget, 0, 1);
  exState = --(*((u16 *) exSave));
  if (((s16) exState) < 0)
  {
    animState = *((s32 *) p2);
    actorState = animState;
    basePtr = *((u8 **) 0x02025FF0);
    baseSave = basePtr;
    limit1 = *((s32 *) (baseSave + 0x174C));
    if (actorState > limit1)
    {
      *((u32 *) (actor + 0x10)) = 0xFFFFE000;
      c = *((u32 *) (exSave + 8)); limit2 = c + 0xFFE00000;
      if (actorState < limit2)
      {
        *((u32 *) (actor + 0x10)) = 0x2000;
      }
      else
      {
        limit3 = (*((u32 *) (exSave + 8))) + 0x800000;
        if (actorState > limit3)
        {
          *((u32 *) (actor + 0x10)) = 0xFFFFE000;
        }
      }
    }
    rnd = scaleByRandom(0x79) + 0x78;
    *((u16 *) exSave) = rnd;
    if ((*((u16 *) (actor + 2))) & 0x11)
    {
      *((u32 *) (actor + 0x10)) = -(*((u32 *) (actor + 0x10)));
      rnd_1 = scaleByRandom(0x79) + 0x78;
      *((u16 *) exSave) = rnd_1;
    }
    a = *((s16 *) (exSave + 4));
    b = 10 - a;
    switchVal = (s16) b;
    switch (switchVal)
    {
      case 0:
        x = (*((s32 *) (actor + 8))) + randomSignedOffset(0xA0000);
        y = (*((s32 *) (actor + 0xC))) + scaleByRandom(0x10000);
        y += 0xC0000;
        rnd = scaleByRandom(0x10000) + 0x10000;
        c_arm = randomSignedOffset(0x10000) + 0xFFFF8000;
        if (randomSignedOffset(*((s32 *) (actor + 8))) < 0)
      {
        createEffectObject(x, y, rnd, c_arm, 3, 2);
      }
      else
      {
        createEffectObject(x, y, -rnd, c_arm, 3, 2);
      }
        upd1 = *((u16 *) (exSave + 4));
        upd1 -= 1;
        *((u16 *) (exSave + 4)) = upd1;
        break;

      case 1:
        x = (*((s32 *) (actor + 8))) + randomSignedOffset(0xA0000);
        animState = *((s32 *) (actor + 0xC));
        y = animState + scaleByRandom(0x10000);
        y += 0x3000000;
        rnd = scaleByRandom(0x10000) + 0x10000;
        c_arm = randomSignedOffset(0xC000) + 0xFFFFC000;
        if (sub_08013D38(*((s32 *) (actor + 8))) < 0)
      {
        createEffectObject(x, y, rnd, c_arm, 2, 1);
        *((u16 *) (exSave + 4)) -= 1;
      }
      else
      {
        createEffectObject(x, y, -rnd, c_arm, 2, 1);
        *((u16 *) (exSave + 4)) -= 1;
      }
        break;

      case 2:
        x = (*((s32 *) (actor + 8))) + randomSignedOffset(0xA0000);
        y = (*((s32 *) (actor + 0xC))) + scaleByRandom(0x10000);
        y += 0xC0000;
        rnd = scaleByRandom(0x10000) + 0x10000;
        c_arm = randomSignedOffset(0x10000) + 0xFFFF8000;
        if (sub_08013D38(*((s32 *) (actor + 8))) >= 0)
      {
        createEffectObject(x, y, rnd, c_arm, 3, 2);
      }
      else
      {
        createEffectObject(x, y, -rnd, c_arm, 3, 2);
      }
        *((u16 *) (exSave + 4)) -= 1;
        break;

      default:
        *((u16 *) (exSave + 4)) -= 1;
        if (((s16) (*((u16 *) (exSave + 2)))) >= 0)
      {
        return;
      }
        *((u16 *) (exSave + 2)) = 0x0004;
        break;

    }

  }
  if ((((p0 && p1) && anim) && actor) && actorTarget)
  {
    *((u16 *) (actor + 2)) = *((u16 *) (actor + 2));
  }
}

