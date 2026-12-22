extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 isGameStatusFlagSet(u16);
extern void spawnTilemapEffect(void *, s32, s32, u16);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern u8 gMainWorkspace[];
extern u8 gTilemapPages[];
extern u8 gScriptCallbackTable[];
extern u8 D_08100AC8[];

void sub_08095D4C(void *entity)
{
  u8 *self;
  u16 *flags;
  u8 *motion;
  s16 slot;
  u8 command;
  s32 *msgPtr;
  u8 *script;
  do
  {
    self = (u8 *) entity;
  }
  while (0);
  do
  {
    do
    {
      do
      {
        flags = *((u16 **) (self + 0xAC));
      }
      while (0);
    }
    while (0);
  }
  while (0);
  do
  {
    do
    {
      do
      {
        allocWorkSlot(self, 0, 0xC, 0);
      }
      while (0);
    }
    while (0);
  }
  while (0);
  do
  {
    do
    {
      do
      {
        motion = *((u8 **) (self + 0x3C));
      }
      while (0);
    }
    while (0);
  }
  while (0);
  if (motion == 0)
  {
    goto callAndReturn;
  }
  {
    u8 *sprite;
    u32 newFlags;
    s32 zero;
    sprite = *((u8 **) (((u8 *) flags) + 4));
    *((s32 *) (motion + 0)) = ((s32) (*((s16 *) sprite))) << 16;
    zero = ((s32) (*((s16 *) (sprite + 2)))) << 16;
    *((s32 *) (motion + 4)) = zero;
    *((u8 **) (motion + 8)) = D_08100AC8 + ((*((u16 *) (sprite + 6))) << 3);
    while (isGameStatusFlagSet(*((u16 *) ((*((u8 **) (motion + 8))) + 4))))
    {
      spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6), ((*((s32 *) motion)) - 0x100000) >> 21, (*((s32 *) (motion + 4))) >> 21, *((u16 *) (*((u8 **) (motion + 8)))));
      spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6), ((*((s32 *) motion)) + 0x100000) >> 21, (*((s32 *) (motion + 4))) >> 21, *((u16 *) ((*((u8 **) (motion + 8))) + 2)));
      callAndReturn:
      sub_080C31E0(self, *((void **) (self + 0x24)));

      return;
    }

    newFlags = (*((u16 *) (self + 2))) | 0x1000;
    zero = 0;
    *((u16 *) (self + 2)) = newFlags;
    slot = *((s16 *) (self + 0x22));
    *((u8 *) ((self + (slot * 2)) + 0x19)) = zero;
  }
  msgPtr = (s32 *) gScriptCallbackTable;
  do
  {
    do
    {
      do
      {
        script = self + 0x18;
      }
      while (0);
    }
    while (0);
  }
  while (0);
  do
  {
    do
    {
      do
      {
        invokeScriptStep(script, self + 0x22, *msgPtr);
      }
      while (0);
    }
    while (0);
  }
  while (0);
  slot = *((s16 *) (self + 0x22));
  *((u8 *) ((self + (slot * 2)) + 0x19)) += 1;
  slot = *((s16 *) (self + 0x22));
  script += slot * 2;
  command = *script;
  ((void (**)(void *)) (*((u32 *) (self + 0x14))))[command](self);
}
