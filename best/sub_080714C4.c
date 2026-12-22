struct Ws714
{
  u8 unk0[0x10];
  s32 field10;
  u8 unk14[0x14ED - 0x14];
  u8 stage;
  u8 unk14EE[0x14FC - 0x14EE];
  s32 field14FC;
  u8 unk1500[0x1510 - 0x1500];
  u8 field1510;
  u8 unk1511[0x1728 - 0x1511];
  s32 field1728;
  s32 field172C;
  u8 unk1730[0x1738 - 0x1730];
  u16 field1738;
  u8 field173A;
};
extern struct Ws714 gMainWorkspace;

extern s32 applyAreaEffectBehavior(void *, void *, void *);
extern void createScriptedObjectFromDef(s32, s32, s32, s32);
extern void sub_080722E0(void *, s32);
extern void *sub_08016A2C(void);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void sub_080C31E4(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern s32 stepDelayTimer(void *, void *);
extern s32 sub_080C364C(s32, s32);
extern void _call_via_r1(void *, void *);
extern s32 gScriptStepCallbacks;
extern s32 gScriptCallbackTable;

void sub_080714C4(u8 *entity)
{
  s32 sum;
  u8 *brain = *((u8 **) (entity + 0x6C));
  u8 *work = brain + 4;
  u8 *target = *((u8 **) (entity + 0x38));
  u8 *workState = work;
  u8 *entry;
  s32 counter;
  u8 temp;

  if (applyAreaEffectBehavior(entity, target, work) != 0)
  {
    return;
  }

  sum = work + 0x4C;
  entry = ((u8 *) 0x080E0150) + (*((s32 *) sum)) * 20;

  do { if (*((s16 *) (target + 4)) != 0xC0)
  {
    *((u16 *) (target + 4)) -= 16;
    *((u16 *) (target + 6)) -= 16;
  }

  counter = *((s32 *) (work + 0x10));
  if ((counter & 0x3F) == 0)
  {
    sum = work + 4;
    createScriptedObjectFromDef(*((s32 *) (brain + 4)) - 0x10000, *((s32 *) sum) - 0xC00,
                 (counter >> 6) - 1, 2);
  }

  if ((gMainWorkspace.field173A != 0x30) || ((*((u32 *) (work + 0x10)) & 0x3F) == 0))
  {
    (*((s32 *) (work + 0x10)))--;
  }

  if (*((s32 *) (work + 0x10)) == 0)
  {
    *((s32 *) (work + 0x1C)) = 0x40000;
    temp = *((u8 *) (entry + 0x10));
    *((u8 *) (work + 0x20)) = temp;
    *((u8 *) (work + 0x21)) = 4;
    do { sub_080722E0(workState, *((u8 *) (work + 0x20))); } while (0);
    *((u8 *) (*((u32 *) (work + 0x3C))) + 1) = gMainWorkspace.field1510 & 5;
    {
      void *p = sub_08016A2C();
      if (p == 0)
      {
        (entity + ((*((s16 *) (entity + 0x22))) * 2))[0x19] = 0;
        { const s32 *gScriptStepCallbacks_ptr = &gScriptStepCallbacks; sub_080C31E8(entity + 0x18, entity + 0x22, 4, *gScriptStepCallbacks_ptr); }
      }
      else
      {
        u8 __rise;
        *((s32 *) (work + 0x24)) = 0x100;
        *((s32 *) (work + 0x40)) = (s32) p;
        __rise = *((u8 *) p + 1);
        *((u8 *) (work + 0x44)) = __rise;
        (entity + ((*((s16 *) (entity + 0x22))) * 2))[0x19] = 0;
        { const s32 *gScriptCmdCallbackTable_ptr = &gScriptCallbackTable; sub_080C31E4(entity + 0x18, entity + 0x22, *gScriptCmdCallbackTable_ptr); }
      }
    }
  }

  {
    s32 v = *((s32 *) entry);
    if ((gMainWorkspace.field1738 & 0x10) == 0)
    {
      v = -v;
    }
    {
      s32 x = *((s32 *) work);
      x = x + sub_080C364C(gMainWorkspace.field1728 + v - x, *((s32 *) (entry + 0xC)));
      *((s32 *) work) = x;
    }
    {
      s32 y = *((s32 *) (work + 4));
      y = y + sub_080C364C(gMainWorkspace.field172C - *((s32 *) (entry + 4)) - y,
                          *((s32 *) (entry + 0xC)));
      *((s32 *) (work + 4)) = y;
    }
  }

  setSpriteScreenPosition(target, workState);
  stepDelayTimer(work + 0x2C, target);

  if (gMainWorkspace.field14FC != 0)
  {
    _call_via_r1(entity, *((void **) (entity + 0x24)));
    return;
  }

  if ((gMainWorkspace.field173A == 0x1C) ||
      ((gMainWorkspace.stage == 0) && (gMainWorkspace.field10 != 0)))
  {
    _call_via_r1(entity, *((void **) (entity + 0x24)));
  } } while (0);
}
