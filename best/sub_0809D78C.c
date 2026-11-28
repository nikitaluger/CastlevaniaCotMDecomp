extern void setObjectAnimation(void *, void *);
extern void advanceAnimTrack(void *, void *);
extern void sub_0809E3B4(void *, void *);
extern void setTrackAnimFrame(s32, void *, u16, s32, s32);
extern void sub_080C31E4(void *, void *, u32);
extern u32 gMainObjTimerCallbacks[];
void sub_0809D78C(u8 *entity)
{
  u8 *sprite;
  u8 *work;
  u8 *anim;
  u8 *parts;
  u8 *timer;
  sprite = *((u8 **) (entity + 0x38));
  work = *((u8 **) (entity + 0x3C));
  do { anim = work + 0x34; } while (0);
  parts = work + 0x48;
  timer = work + 0x84;
  *timer = (*timer) + 1;
  switch ((*timer) & 0x1F)
  {
    case 7:

    case 0x1F:
      *((u32 *) (work + 0xC)) = (*((u32 *) (work + 0xC))) + 0xFFFF0000;
      break;

    case 0xF:

    case 0x17:
      *((u32 *) (work + 0xC)) = (*((u32 *) (work + 0xC))) + 0x20000;
      break;

  }

  setObjectAnimation(sprite, work + 0x34);
  do
  {
    advanceAnimTrack(sprite, anim);
    sub_0809E3B4(*((void **) (parts + 0x20)), parts + 0x14);
  }
  while (0);
  if ((*((u8 *) (parts + 0x14))) == 4)
  {
    setTrackAnimFrame((s32) sprite, anim, 0x14, 0xFFFF0000, 0);
  }
  *((u8 *) ((entity + ((*((s16 *) (entity + 0x22))) * 2)) + 0x19)) = 0;
  {
    u32 *cmdTable;
    cmdTable = gMainObjTimerCallbacks;
    sub_080C31E4(entity + 0x18, entity + 0x22, *cmdTable);
  }
}

