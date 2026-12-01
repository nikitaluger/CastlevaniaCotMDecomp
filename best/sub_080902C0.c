s32 isGameStatusFlagSet(u16);
void setObjectAnimationFrame(void *, void *, s16, s32);
void playSound(s32);
extern s16 gFlaggedAiAnimTable[][2];
extern void *gScriptStepCallbacks;
void sub_080902C0(void *entity)
{
  void **__base_gScriptStepCallbacks;
  u8 *self = (u8 *) entity;
  void *sprite = *((void **) (self + 0x38));
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *dest = work + 0x20;
  s32 status;
  void **handlerPtr;
  status = isGameStatusFlagSet(*((u16 *) ((*((u8 **) (work + 0x1C))) + 2)));
  if (status == 0)
  {
    setObjectAnimationFrame(sprite, dest, gFlaggedAiAnimTable[*((u32 *) work)][0], 0);
    *((u16 *) ((*((vu32 *) (work + 4))) + 6)) = 4;
    *((u16 *) ((*((vu32 *) (work + 4))) + 8)) = 10;
    *((u16 *) ((*((vu32 *) (work + 4))) + 0xA)) = 0;
    *((u16 *) ((*((vu32 *) (work + 4))) + 0xC)) = 0xFFF6;
    *((u8 *) (((((u32) (*((s16 *) (self + 0x22)))) * 2) + ((u32) entity)) + 0x19)) = 0;
    __base_gScriptStepCallbacks = &gScriptStepCallbacks;
    handlerPtr = __base_gScriptStepCallbacks;
    do
    {
      do
      {
        ((void (*)(void *, void *, s32)) *handlerPtr)(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, 1);
      }
      while (0);
    }
    while (0);
  }
  else
  {
    unsigned int flag = *((s16 *) (work + 0x16));
    if (flag != 1)
    {
      return;
    }
    setObjectAnimationFrame(sprite, dest, gFlaggedAiAnimTable[*((u32 *) work)][1], 0);
    sprite = 0;
    *((u16 *) (work + 0x14)) = flag;
    playSound(0x1B2);
    *((u8 *) (((((u32) (*((s16 *) (self + 0x22)))) * 2) + ((u32) entity)) + 0x19)) = 0;
    handlerPtr = __base_gScriptStepCallbacks;
    do
    {
      do
      {
        ((void (*)(void *, void *, s32)) *handlerPtr)(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, (s32) handlerPtr);
      }
      while (0);
    }
    while (0);
  }
}
