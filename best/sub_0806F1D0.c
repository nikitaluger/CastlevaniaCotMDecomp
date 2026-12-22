extern s32 checkGlobalStateChange(void *, void *, void *);
extern void sub_080C31E0(void *, void *);
extern void advanceRoomScroll(void *, s32);
extern void setSpriteScreenPosition(void *, void *);
extern void playSound(u16);
extern void invokeScriptStep(void *, void *, s32);
struct GameWorkspace
{
  u8 _0[0x1510];
  u8 f1510;
  u8 _1[0x1728 - 0x1511];
  s32 f1728;
  s32 f172C;
  u8 _2[0x173A - 0x1730];
  u8 f173A;
  u8 _3[0x1744 - 0x173B];
  s32 f1744;
  s32 f1748;
};
extern struct GameWorkspace gMainWorkspace;
void sub_0806F1D0(void *self_in)
{
  void *self;
  u8 *s;
  u8 *actor;
  u8 *view;
  u16 *modePtr;
  s32 v_a;
  s32 v_b;
  int temp;
    u8 *other;
    u32 *temp2;
  s = (u8 *) self_in;
  actor = (void *)((*((u8 **) (s + 0x6C)))); actor = (void *)((char *)actor + (s32)(4));
  self = self_in;
  do
  {
    do
    {
      do
      {
        view = *((u8 **) (s + 0x38));
      }
      while (0);
    }
    while (0);
  }
  while (0);
  if (checkGlobalStateChange(self, view, actor) != 0)
  {
    return;
  }
  if ((--(*((s32 *) (actor + 0x10)))) != 0)
  {
    return;
  }
  if (((u8) (gMainWorkspace.f173A - 0x10)) > 1)
  {
    do
    {
      sub_080C31E0(self, *((void **) (s + 0x24)));
    }
    while (0);
    return;
  }
  advanceRoomScroll(self, 1);
  modePtr = (u16 *) (s + 0x84);
  if ((*modePtr) == 2)
  {
    *((s32 *) actor) = gMainWorkspace.f1744;
  }
  else
  {
    *((s32 *) actor) = gMainWorkspace.f1728;
  }
  temp2 = (u32 *) (view + 0x24);
  *((s32 *) (actor + 4)) = (0xFFEA0000) + (((*modePtr) == 2) ? (s32) (gMainWorkspace.f1748) : (s32) (gMainWorkspace.f172C));
  setSpriteScreenPosition(view, actor);
  *((u8 *) (view + 0x2A)) |= 0x40;
  *temp2 = 0x0847297C;
  {
    u16 flags;
    other = *((u8 **) (((u8 *) self) + 0x28));
    flags = *((u16 *) ((*((u8 **) (other + 0x38))) + 2));
    if ((flags & 0x10) != 0)
    {
      *((u16 *) (view + 2)) |= 0x10;
    }
    else
    {
      *((u16 *) (view + 2)) &= 0xFFEF;
    }
  }
  {
    other = *((u8 **) (actor + 0x3C));
    other[1] = gMainWorkspace.f1510 & 5;
  }
  if ((*modePtr) == 1)
  {
    do
    {
      temp = (*((u16 *) (view + 2))) & 0x10;
    }
    while (0);
    v_a = (temp != 0) ? (0xFFFE4000) : (0x1C000);
    *((s32 *) (actor + 8)) = v_a;
    *((s32 *) (actor + 0xC)) = 0xFFFC0000;
  }
  else
  {
    do
    {
      do
      {
        do
        {
          v_b = (((*((u16 *) (view + 2))) & 0x10) != 0) ? (0xFFFE0000) : (0x20000);
        }
        while (0);
      }
      while (0);
    }
    while (0);
    *((s32 *) (actor + 0xC)) = 0xFFFB0000;
    *((s32 *) (actor + 8)) = v_b;
  }
  *((u16 *) (view + 4)) = 0x100;
  *((u16 *) (view + 6)) = 0x100;
  *((u16 *) (view + 8)) = 0;
  playSound(0x94);
  {
    *((u8 *) ((s + ((*((s16 *) (s + 0x22))) * 2)) + 0x19)) = 0;
    invokeScriptStep(s + 0x18, s + 0x22, *((s32 *) 0x08671BB0));
  }
}

