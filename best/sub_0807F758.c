s32 applyAreaEffectBehavior(void *, s32, void *);
void sub_0807F758(void *entity)
{
  u8 *e;
  u8 *comp;
  
  s32 stateObj;
  unsigned long action;
  do { e = (u8 *) entity; } while (0);
  comp = *((u8 **) (e + 0x6C));
  e = comp + 4;
  do { do { stateObj = *((s32 *) (((u8 *) entity) + 0x38)); } while (0); } while (0);
  action = applyAreaEffectBehavior(entity, (double) stateObj, e);
  if (((float) action) == 0)
  {
    return;
  }
}

