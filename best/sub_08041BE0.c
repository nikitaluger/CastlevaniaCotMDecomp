extern void sub_080148D8(void *, s32);
extern void sub_080C31E8(void *, void *, s32, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void sub_080C31E0(void *, void *);
extern s32 absXFromFocus(s32);
extern s32 sub_080145D8(s32, s32, s32, s32);
extern void setObjectAnimationFrame(s32, void *, u16, u8);
inline static s16 inline_fn(u8 *arg0)
{
  return *((s16 *) arg0);
}

void sub_08041BE0(void *arg0)
{
  s32 dir;
  s32 flag;
  u8 *sprite;
  u8 *work;
  void *animTrack;
  u8 *motion;
  u16 saved;
  u16 *temp;
  u8 upd2;
  flag = 0;
  sprite = *((u8 **) (((u8 *) arg0) + 0x38));
  work = *((u8 **) (((u8 *) arg0) + 0x3C));
  { u8 *__fence_work; __fence_work = work; animTrack = __fence_work + 0x34; }
  { u8 *__fence_work; do { __fence_work = work; } while (0); do { motion = __fence_work + 0x48; } while (0); }
  do { do { do { saved = *((u16 *) (motion + 2)); } while (0); } while (0); } while (0);
  temp = (u16 *) (motion + 2);
  *temp = 0;
  { u8 *__fence_work; do { __fence_work = work; } while (0); sub_080148D8(sprite, *((s32 *) (__fence_work + 8))); }
  do { do { do { motion[0] = motion[0] + 1; } while (0); } while (0); } while (0);
  if (((u8) motion[0]) == 5)
  {
    do { do { do { motion[0] = 0; } while (0); } while (0); } while (0);
    *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) = 0;
    {
      void **cbTable;
      do { cbTable = (void **) 0x08671BD0; } while (0);
      sub_080C31E8(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, 5, *cbTable);
    }
      for (;;)
      {
      {
 *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) += 1;
      }
      if (!(0)) {
          break;
      }
      }
    sub_080C31E0(((u8 *) arg0), (*((void ***) (((u8 *) arg0) + 0x14)))[*((((u8 *) arg0) + 0x18) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2))]);
    }
  else
  {
    *((s32 *) ((*((u8 **) (((u8 *) arg0) + 0x3C))) + 0x14)) = 0;
    do { dir = ((*((u16 *) (sprite + 2))) & 0x10) ? (0x8000) : ((s32) 0xFFFF8000); } while (0);
    *((s32 *) ((*((u8 **) (((u8 *) arg0) + 0x3C))) + 0x10)) = dir;
    if (absXFromFocus(*((s32 *) (work + 8))) <= 0x005FFFFF)
    {
do {
      flag = 1;
      *((s32 *) (work + 0x10)) = -(*((s32 *) (work + 0x10)));
} while (0);
}
    if ((sub_080145D8(*((s32 *) (work + 8)), (*((s32 *) (work + 0xC))) + 0x100000, 0x300000, 0x200000) == 0) || ((flag != 0) && ((saved & 1) != 0)))
    {
      setObjectAnimationFrame((s32) sprite, animTrack, 0, 0);
      *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) = 0;
      {
        void **timerTable;
        timerTable = (void **) 0x08671BB0;
        invokeScriptStep(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, *timerTable);
      }
        do {  upd2 = (*((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19))) + 1; 
  *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) = upd2; } while (0);
      sub_080C31E0(((u8 *) arg0), (*((void ***) (((u8 *) arg0) + 0x14)))[*((((u8 *) arg0) + 0x18) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2))]);
    }
    else
    {
      *((u8 *) ((((u8 *) arg0) + (inline_fn(((u8 *) arg0) + 0x22) * 2)) + 0x19)) = 0;
      {
        void **cbTable;
        do { cbTable = (void **) 0x08671BD0; } while (0);
        sub_080C31E8(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, 2, *cbTable);
      }
        do { *((u8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) += 1; } while (0);
      sub_080C31E0(((u8 *) arg0), (*((void ***) (((u8 *) arg0) + 0x14)))[*((((u8 *) arg0) + 0x18) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2))]);
    }
    }
}

