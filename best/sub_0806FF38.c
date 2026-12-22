extern u8 gMainWorkspace[];
extern u8 gScriptCallbackTable[];
extern s32 applyAreaEffectBehavior(void *, void *, void *);
extern s32 createScriptedObjectFromDef(s32, s32, u32, u8);
extern void playSound(u16);
extern void sub_08003AC8(void *, s32, void *);
extern void setSpriteScreenPosition(void *);
extern void stepDelayTimer(void *, void *);
void sub_0806FF38(u8 *entity_in)
{
  u8 * entity;
  u8 *work;
  u8 *vec;
  u8 *target;
  u32 tmp;
  s32 delta_1;
  s32 delta_2;
  work = *((u8 **) (entity_in + 0x6C));
  entity = entity_in;
  do { do { do { do { vec = (void *) work; } while (0); } while (0); } while (0); } while (0); do { do { do { vec = (void *) (((char *) vec) + ((s32) 4)); } while (0); } while (0); } while (0);
  loop_goto_1:
  {
 target = *((u8 **) (entity + 0x38));
  }
  if (0)
  {
      goto loop_goto_1;
  }
  if (applyAreaEffectBehavior(entity, target, vec) != 0)
  {
    return;
  }
  if (gMainWorkspace[0x14EC] != 2)
  {
    u8 *target_copy_a1;
    if ((*((s16 *) (target + 4))) != 0x100)
    {
      *((u16 *) (target + 4)) -= 0x10;
      *((u16 *) (target + 6)) -= 0x10;
    }
    do { do { delta_1 = *((u32 *) (vec + 0x10)); } while (0); } while (0);
    if ((delta_1 & 0x3F) == 0)
    {
      do { do { do { do { do {
  s32 temp; temp = delta_1 >> 6; createScriptedObjectFromDef((*((s32 *) (work + 4))) - 0x10000, (((((((((((((*((s32 *) (vec + 4))) - 0xC0000) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF, temp - 1, 2); } while (0); } while (0); } while (0); } while (0); } while (0);
      if ((*((u32 *) (vec + 0x10))) & 0x40)
      {
        playSound(0x92);
      }
      else
      {
        playSound(0x93);
      }
    }
    if ((gMainWorkspace[0x173A] == 0x30) && (((*((u32 *) (vec + 0x10))) & 0x3F) == 0))
    {
      *((u32 *) (vec + 0x10)) -= 1;
    }
    if ((*((u32 *) (vec + 0x10))) == 0)
    {
      { u8 *__fence_vec; do { __fence_vec = vec; } while (0); sub_08003AC8(__fence_vec + 0x2C, 0, (void *) 0x08472A80); }
      do { do { delta_2 = (*((s16 *) (work + 0x22))) << 1; } while (0); } while (0);
      *((u16 *) (work + delta_2)) = 0x8080;
    }
    target_copy_a1 = target;
  }
  else
  {
    u8 *target_copy_a2;
    tmp = *((u32 *) (vec + 0x24));
    do { do { stepDelayTimer(entity, vec); } while (0); } while (0);
    target_copy_a2 = target;
  }
  do { do { do { setSpriteScreenPosition(vec + 0x2C); } while (0); } while (0); } while (0);
}

