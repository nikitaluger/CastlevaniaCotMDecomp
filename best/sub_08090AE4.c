extern u8 *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern u8 *GetGameStateTableEntry(void *);
extern s32 isGameStatusFlagSet(s32);
extern void spawnTilemapEffect(void *, s32, s32, s32);
extern void sub_08090F50(void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
void sub_08090AE4(void *arg)
{
  u8 *__repair_entry_ret;
u8 *__repair_phase___repair_entry_ret;
u8 *__repair_phase___repair_phase___repair_entry_ret;
  u8 *__base_gCameraState;
  u8 *__base_gMainWorkspace;
  u8 *a;
  u8 *sprite;
  u8 *work;
  
  u8 *tbl;
u8 *__repair_phase_tbl;
  
  u32 v1;
  u32 v2;
  u8 *ret;
  
  do { do { do { a = (u8 *) arg; } while (0); } while (0); } while (0);
  do { __repair_entry_ret = *((u8 **) (a + 0xAC)); } while (0);
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    return;
  }
  *((u32 *) (a + 0x38)) = (u32) sprite;
  do { do { do { allocWorkSlot(a, 0, 0x18, 0); } while (0); } while (0); } while (0);
  do { do { do { work = *((u8 **) (a + 0x3C)); } while (0); } while (0); } while (0);
  if (work == 0)
  {
    return;
  }
  *((u32 *) (work + 4)) = *((u32 *) (a + 0x24));
  *((u32 *) (a + 0x24)) = (u32) sub_08090F50;
  __repair_phase___repair_entry_ret = *((u8 **) (__repair_entry_ret + 4));
  *((u32 *) (work + 8)) = (u32) (((s32) (*((s16 *) (__repair_phase___repair_entry_ret + 0)))) << 16);
  *((u32 *) (work + 0xC)) = (u32) (((s32) (*((s16 *) (__repair_phase___repair_entry_ret + 2)))) << 16);
  do { __base_gCameraState = gCameraState; } while (0);
  __base_gMainWorkspace = gMainWorkspace;
  tbl = ((u8 *) (gCameraState + 0x1278)) + (((*((u8 *) (__base_gMainWorkspace + 0x18A8))) + 1) * 64);
  do
  {
    __repair_entry_ret = ret;
    do
    {
      v1 = *((u32 *) tbl);
    }
    while (0);
    __repair_rows:
    {
      *((u32 *) (sprite + 0x14)) = (*((u32 *) (work + 8))) - ((v1 + 0x8000) & 0xFFFF0000);
      do
      {
        tbl = ((u8 *) (gCameraState + 0x127C)) + (((*((u8 *) (__base_gMainWorkspace + 0x18A8))) + 1) * 64);
      }
      while (0);
      do
      {
        do
        {
          do
          {
            v2 = *((u32 *) tbl);
          }
          while (0);
        }
        while (0);
      }
      while (0);
      *((u32 *) (sprite + 0x18)) = (*((u32 *) (work + 0xC))) - ((v2 + 0xFFFF8000) & 0xFFFF0000); ret = GetGameStateTableEntry(a);
    }

    if (!(0))
    {
    *((u32 *) (work + 0x14)) = (u32) ret;
    do
    {
      if (isGameStatusFlagSet(*((u16 *) (__repair_entry_ret + 4))) != 0)
      {
        __repair_phase_tbl = ((u8 *) (__base_gCameraState + 0x12A0)) + ((*((u8 *) (__base_gMainWorkspace + 0x18A8))) * 64);
        do
        {
          do
          {
            do
            {
              spawnTilemapEffect(__repair_phase_tbl, (*((s32 *) (work + 8))) >> 21, (*((s32 *) (work + 0xC))) >> 21, *((u16 *) (__repair_entry_ret + 2)));
            }
            while (0);
          }
          while (0);
        }
        while (0);
        return;
      }
    }
    while (0);
    __repair_phase___repair_phase___repair_entry_ret = (u8 *) allocEffectPart();
    *((u32 *) work) = (u32) __repair_phase___repair_phase___repair_entry_ret;
    __repair_phase___repair_phase___repair_entry_ret[3] = 0;
  }
    else {
      goto __repair_rows;
    }}
  while (0);
  *((u16 *) (__repair_phase___repair_phase___repair_entry_ret + 4)) = 0;
  *((u16 *) (__repair_phase___repair_phase___repair_entry_ret + 6)) = 0xC;
  *((u16 *) (__repair_phase___repair_phase___repair_entry_ret + 8)) = 0xC;
  *((u16 *) (__repair_phase___repair_phase___repair_entry_ret + 0xA)) = 0x10;
  *((u16 *) (__repair_phase___repair_phase___repair_entry_ret + 0xC)) = 0x10;
  *((u16 *) (__repair_phase___repair_phase___repair_entry_ret + 0xE)) = 0;
  *((u32 *) (__repair_phase___repair_phase___repair_entry_ret + 0x10)) = (u32) sprite;
  *((u16 *) (a + 0x14)) = 0;
  __repair_phase___repair_phase___repair_entry_ret = sprite + 0x2A;
  *__repair_phase___repair_phase___repair_entry_ret &= 0xBF;
  {
    unsigned char andMask;
    andMask = ~0x1000;
    do { do { do { andMask &= *((u16 *) (a + 2)); } while (0); } while (0); } while (0);
    *((u16 *) (a + 2)) = andMask;
  }
}

