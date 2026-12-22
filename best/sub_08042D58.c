extern void stepAnimationTrack(void *, void *);
extern void setAnimationFrame(s32, void *, s32, s32);
extern s32 signOf(s32);
extern s32 signedRemainder(s32, s32);
extern s32 isObjectInView(s32, s32, s32, s32, s32, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u8 gMainWorkspace[];
extern void *gScriptStepCallbacks;

void sub_08042D58(u8 *mainObj)
{
  u8 *view;
  void *sl;
  u8 *st;
  u8 *anim;
  u8 *frame;
  u8 *base;
  s32 *table;
  s32 sum;
  s32 idx;
  s32 result;
  s32 chunk;
  u16 bits;
  s16 frameCount;
  view = *(u8 **) (mainObj + 0x38);
  sl = *((void **) (mainObj + 0xAC));
  do { do { do { st = *(u8 **) (mainObj + 0x3C); } while (0); } while (0); } while (0);
  do { anim = st + 0x34; } while (0);
  frame = (void *) ((0x48) + (s32) st);
  base = gMainWorkspace;
  table = (s32 *) (base + (s32) 0x189C);
  do { do { do { sum = *((s32 *) (st + 8)) + *((s32 *) (st + 0xC)); } while (0); } while (0); } while (0);

  if (sum < 0)
  {
    sum += 0xFFFF;
  }
  idx = sum >> 16;
  do { result = signedRemainder(table[0] + idx, 0xB4); } while (0);
  setAnimationFrame((s32) view, anim, 0, 1);
  if ((result == 0) && ((*((u16 *) (*((void **) (sl + 4)) + 6))) & 3) == 0)
  {
    u16 bits_arm;
    if (signOf(*((s32 *) (st + 8))) > 0)
    {
      bits_arm = *((u16 *) (view + 2)) | 0x10;
    }
    else
    {
      bits_arm = 0;
    }
    *((u16 *) (view + 2)) = bits_arm;
  }
  if (result == 10)
  {
    do { do { do { chunk = isObjectInView(*((s32 *) (st + 8)), *((s32 *) (st + 0xC)) + (s32) 0xFFF00000, 0, 0, 0, 0); } while (0); } while (0); } while (0);
    if (chunk == 1)
    {
      *((u16 *) (frame + 2)) = chunk;
    }
  }
  frameCount = *((s16 *) (frame + 2));
  if (frameCount == 1)
  {
    if (((u32) (result - 10)) <= 0x13)
    {
      u8 *step;
      step = (void *) (((2 * *((s16 *) (mainObj + 0x22)))) + (s32) mainObj);
      if ((*((u8 *) (step + 0x19)) & frameCount) == 0)
      {
do {
        chunk = *((u16 *) view); bits = chunk & 0xFFF;
        bits |= 0xE000;
        *((u16 *) view) = bits;
} while (0);
}
    }
    if (result == 30)
    {
      *((u16 *) (frame + 2)) = 0;
      {
        u8 *step;
        step = (void *) (((2 * *((s16 *) (mainObj + 0x22)))) + (s32) mainObj);
        *((u8 *) (step + 0x19)) = 0;
      }
      sub_080C31E8(mainObj + 0x18, mainObj + 0x22, 1, *((s32 *) gScriptStepCallbacks));
    }
  }
}
