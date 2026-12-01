extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *);
extern u16 scalePercentSaturate16(u16, u16);
extern void startEffectTimer(void *, s32, void *);
extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern s32 gMainObjTimerCallbacks[];
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E4(void *, void *, s32);
void sub_08083CCC(void *entity)
{
unsigned char * __repair_loop_constant;

  u8 *self = (u8 *) entity;
  u8 *owner = *((u8 **) (self + 0x6C));
  u8 *view = *((u8 **) (((u8 *) entity) + 0x38));
  u8 *body = owner + 4;
  void *part;
  u8 *gs = gGameStatus;
  void **temp;
  void **temp_b1;
  int temp2;
  __repair_loop_constant = gMainWorkspace;
part = allocEffectPart();
  temp = (void **) (body + 0x2C);
  *temp_b1 = part;
  if (part == 0)
  {
    cleanupFailedEffectSpawn(entity);
    return;
  }
  *((u32 *) (body + 0x30)) = 0;
  *((u32 *) (body + 0x34)) = 0;
  *((u32 *) (body + 0x38)) = 0;
  *((u32 *) (body + 0x3C)) = 0;
  temp2 = gMainWorkspace[0x1728] & 1;
  *((u8 *) ((*((u8 **) (body + 0x2C))) + 1)) = temp2;
  *((u8 *) ((*((u8 **) (body + 0x2C))) + 2)) = 2;
  *((u8 *) ((*((u8 **) (body + 0x2C))) + 3)) = 8;
  do
  {
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 4)) = gs[0x304];
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 6)) = 4;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 8)) = 4;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0xA)) = 0;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0xC)) = 0;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0xE)) = scalePercentSaturate16(*((u16 *) (gMainWorkspace + 0x172C)), 100);
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0x16)) = 0x1E;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0x18)) = 0x83;
    *((u8 **) ((*((u8 **) (body + 0x2C))) + 0x10)) = view;
    *((void **) (body + 0x18)) = *((void **) (self + 0x24));
  }
  while (0);
  do { *((void **) (((u8 *) entity) + 0x24)) = (void *) 0x08671BB0;
  *((u16 *) (view + 4)) = 0x100;
  *((u16 *) (view + 6)) = 0x100;
  *((u32 *) (view + 0x24)) = (u32) 0x084FCB00;
  startEffectTimer(owner + 0x20, 0, (void *) 0x084FC524);
  {
    if ((*((s32 *) (self + 0x7C))) == 1)
    {
      u16 v = *((u16 *) ((*((u8 **) ((*((u8 **) (self + 0x28))) + 0x38))) + 2));
      if (v & 0x10)
      {
        *((s32 *) (owner + 4)) = (*((s32 *) (__repair_loop_constant + 0x1728))) + 0xFFF60000;
        *((s32 *) (body + 0x28)) = (s32) 0xFFFE0000;
      }
      else
      {
        *((s32 *) (owner + 4)) = (*((s32 *) (__repair_loop_constant + 0x1728))) + 0xA0000;
        *((s32 *) (body + 0x28)) = 0x20000;
      }
      *((s32 *) (body + 0x24)) = (*((s32 *) (__repair_loop_constant + 0x172C))) + 0xFFE80000;
      *((s32 *) (body + 0x2C)) = (s32) 0xFFFE0000;
    }
    else
    {
      u16 v = *((u16 *) ((*((u8 **) ((*((u8 **) (self + 0x28))) + 0x38))) + 2));
      if (v & 0x10)
      {
        *((s32 *) (owner + 4)) = (*((s32 *) (__repair_loop_constant + 0x1728))) + 0xFFF80000;
        *((s32 *) (body + 0x28)) = (s32) 0x80000000;
      }
      else
      {
        *((s32 *) (owner + 4)) = (*((s32 *) (__repair_loop_constant + 0x1728))) + 0x80000;
        *((s32 *) (body + 0x28)) = 0x8000;
      }
      *((s32 *) (body + 0x24)) = (*((s32 *) (__repair_loop_constant + 0x172C))) + 0xFFF00000;
      *((s32 *) (body + 0x2C)) = (s32) 0xFFFC0000;
    }
  }
  *((u8 *) ((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19)) = 0;
  sub_080C31E4(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, *gMainObjTimerCallbacks); } while (0);
  do { {
    void *tbl = *((void **) (self + 0x14));
    u8 index = *((u8 *) ((self + 0x18) + ((*((s16 *) (self + 0x22))) * 2)));
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) += 1;
    sub_080C31E0(entity, *((void **) (((u8 *) tbl) + (index * 4))));
  } } while (0);
}

