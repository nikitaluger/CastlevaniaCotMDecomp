extern u8 gCameraState[];
extern u8 D_02025368[];
extern u32 gScriptStepCallbacks[];
extern void sub_080C31E8(void *, void *, s32, u32);
extern s32 sub_0800B8C4(u8 *, s32);
extern s32 sub_080103F0(u32);
extern void sub_08005E80(u32);
inline static u8 *inline_fn(u8 *arg0)
{
  return arg0;
}

void sub_0800AB2C(u8 *self)
{
  u8 dead_count_0;
  u8 dead_count_1;
  u8 dead_count_2;
  u8 dead_count_3;
  u8 dead_count_4;
  u32 base;
  u32 t;
  u8 *idxp;
  u8 *idxp_b1;
  u32 i;
  s32 v;
  u8 *entry;
  u8 *entry_b1;
  dead_count_0 = 0;
  dead_count_1 = 0;
  dead_count_2 = 0;
  dead_count_3 = 0;
  dead_count_4 = 0;
  (void) (&base);
  do
  {
    do
    {
      base = *((volatile u32 *) (self + 0x3C));
    }
    while (0);
  }
  while (0);
  do
  {
    i = *((u8 *) ((*((volatile u32 *) (self + 0x3C))) + (0xC7 << 3)));
  }
  while (0);
  if (((u8) i) != 0)
  {
    do
    {
      do
      {
        t = sub_0800B8C4(self, 0);
      }
      while (0);
      dead_count_0++;
      dead_count_1++;
      dead_count_2++;
      dead_count_3++;
      dead_count_4++;
    }
    while (0);
    if (t == 0)
    {
      u8 *cam_a1;
      cam_a1 = gCameraState;
      if (((*((u16 *) (cam_a1 + 0x146C))) & 1) != 0)
      {
        if (sub_080103F0(*((u8 *) (self + 0x50))) != 0)
        {
          do { sub_08005E80(0x157); } while (0);
          *((u8 *) (self + 0x5C)) = t;
          *((u8 *) (self + 0x58)) = t;
          do { do { do { idxp = (void *) ((0x58) + (s32) self); } while (0); } while (0); } while (0);
          for (i = 0; i < 8; i++)
          {
            if ((*((u8 *) ((base + (0xC0 << 3)) + i)) = D_02025368[1 + i]) != 0)
            {
              *idxp = i;
            }
          }

          do { do { do { v = *((s8 *) idxp); } while (0); } while (0); } while (0);
          if ((*((u8 *) ((base + (0xC0 << 3)) + v))) != 0)
          {
            *idxp = (*idxp) + 1;
          }
          i = *idxp;
          if ((*((s8 *) idxp)) == 8)
          {
            *idxp_b1 = ((u8) i) - 1;
          }
          *((u8 *) (base + 0x635)) = 4;
          do
          {
            do
            {
              entry = inline_fn(self + ((*((s16 *) (self + 0x22))) * 2));
            }
            while (0);
          }
          while (0);
          entry[0x17] = 0;
          do
          {
            sub_080C31E8(self + 0x18, self + 0x22, 0x10, *((u32 *) ((2 << 2) + ((u8 *) gScriptStepCallbacks))));
          }
          while (0);
        }
      }
    }
  }
  else
  {
    entry = gCameraState;
    if (((*((u16 *) (entry + 0x146C))) & 3) != 0)
    {
      sub_08005E80(0x159);
      *((u8 *) (base + 0x635)) = (u8) i;
      do
      {
        do
        {
          entry_b1 = (void *) ((((*((s16 *) (self + 0x22))) * 2)) + (s32) self);
        }
        while (0);
      }
      while (0);
      entry_b1[0x17] = (u8) i;
      do
      {
        do
        {
          sub_080C31E8(self + 0x18, self + 0x22, 0x10, *((u32 *) ((2 << 2) + ((u8 *) gScriptStepCallbacks))));
        }
        while (0);
      }
      while (0);
    }
  }
}

