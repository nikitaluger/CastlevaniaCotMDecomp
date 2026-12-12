extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *);
extern u16 scalePercentSaturate16(u16, u16);
extern void startEffectTimer(void *, s32, void *);
extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern s32 gScriptCmdCallbackTable[];
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);
void sub_08083CCC(void *entity)
{
  unsigned char *__repair_loop_constant;
  u8 *owner;
  u8 *view;
  u8 *body;
  void *part;
  void **temp;
  void **temp_b1;
  int temp2;
  u8 temp3;
  u8 temp3_b1;
  body = (owner = *((u8 **) (((u8 *) entity) + 0x6C))) + 4;
  view = *((u8 **) (((u8 *) entity) + 0x38));
  __repair_loop_constant = gMainWorkspace;
  part = allocEffectPart();
  *temp_b1 = part;
  view = body + 0x2C;
  temp = (void **) view;
  if (part == 0)
  {
    do
    {
      cleanupFailedEffectSpawn(entity);
    }
    while (0);
    return;
  }
  *((u32 *) (body + 0x30)) = 0;
  *((u32 *) (body + 0x34)) = 0;
  *((u32 *) (body + 0x38)) = 0;
  *((u32 *) (body + 0x3C)) = 0;
  temp3_b1 = *((u8 *) (0x1728 + ((u8 *) gMainWorkspace)));
  temp2 = temp3_b1 & 1;
  do
  {
    *((u8 *) ((*((u8 **) (body + 0x2C))) + 1)) = temp2;
    *((u8 *) ((*((u8 **) (body + 0x2C))) + 2)) = 2;
    *((u8 *) ((*((u8 **) (body + 0x2C))) + 3)) = 8;
  }
  while (0);
  do
  {
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 4)) = gGameStatus[0x304];
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 6)) = 4;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 8)) = 4;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0xA)) = 0;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0xC)) = 0;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0xE)) = scalePercentSaturate16(*((u16 *) (gMainWorkspace + 0x172C)), 100);
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0x16)) = 0x1E;
    *((u16 *) ((*((u8 **) (body + 0x2C))) + 0x18)) = 0x83;
    *((u8 **) ((*((u8 **) (body + 0x2C))) + 0x10)) = view;
    *((void **) (body + 0x18)) = *((void **) (((u8 *) entity) + 0x24));
  }
  while (0);
  {
    *((void **) (((u8 *) entity) + 0x24)) = (void *) 0x08671BB0;
    *((u16 *) (view + 4)) = 0x100;
    *((u16 *) (view + 6)) = 0x100;
    *((u32 *) (view + 0x24)) = (u32) 0x084FCB00;
    startEffectTimer(owner + 0x20, 0, (void *) 0x084FC524);
    {
      if ((*((s32 *) (((u8 *) entity) + 0x7C))) == 1)
      {
        if ((*((u16 *) ((*((u8 **) ((*((u8 **) (((u8 *) entity) + 0x28))) + 0x38))) + 2))) & 0x10)
        {
          view = body + 0x28;
          *((s32 *) (owner + 4)) = (*((s32 *) (__repair_loop_constant + 0x1728))) + 0xFFF60000;
          *((s32 *) view) = (s32) 0xFFFE0000;
          do
          {
            *((s32 *) (body + 0x24)) = (*((s32 *) (__repair_loop_constant + 0x172C))) + 0xFFE80000;
          }
          while (0);
        }
        else
        {
          int temp2_a1;
          temp2_a1 = *((s32 *) (gMainWorkspace + 0x1728));
          *((s32 *) (owner + 4)) = temp2_a1 + 0xA0000;
          *((s32 *) (body + 0x28)) = 0x20000;
          do
          {
 do { *((s32 *) (body + 0x24)) = (*((s32 *) (__repair_loop_constant + 0x172C))) + 0xFFE80000; } while (0);
          }
          while (0);
        }
        *((s32 *) (body + 0x2C)) = (s32) 0xFFFE0000;
      }
      else
      {
        int temp2;
        if ((*((u16 *) ((*((u8 **) ((*((u8 **) (((u8 *) entity) + 0x28))) + 0x38))) + 2))) & 0x10)
        {
          temp_b1 = (void *) (*((s32 *) (__repair_loop_constant + 0x1728))); *((s32 *) (owner + 4)) = (u32) temp_b1 + 0xFFF80000;
          *((s32 *) (body + 0x28)) = (s32) 0x80000000;
        }
        else
        {
          int temp2;
          temp2 = *((s32 *) (__repair_loop_constant + 0x1728));
          *((s32 *) (owner + 4)) = temp2 + 0x80000;
          *((s32 *) (body + 0x28)) = 0x8000;
        }
        *((s32 *) (body + 0x24)) = (*((s32 *) (__repair_loop_constant + 0x172C))) + 0xFFF00000;
        *((s32 *) (body + 0x2C)) = (s32) 0xFFFC0000;
      }
    }
    *((u8 *) ((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19)) = 0;
    startScriptStep(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, *gScriptCmdCallbackTable);
  }
  do
  {
    {
      void *tbl;
      temp3_b1 = *((u8 *) ((((u8 *) entity) + 0x18) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)));
      *((u8 *) ((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19)) += 1;
      tbl = *((void **) (((u8 *) entity) + 0x14));
      sub_080C31E0(entity, *((void **) (((u8 *) tbl) + temp3_b1 * 4)));
    }
  }
  while (0);
}
