struct S02025FF0
{
  u8 pad0[0x24];
  u32 f24;
  u8 pad28[0x02];
  u16 f2A;
  u8 pad2C[0x14C1];
  u8 f14ED;
  u8 pad14EE[0x23A];
  u32 f1728;
  u32 f172C;
  u8 pad1730[8];
  u16 f1738;
};
extern struct S02025FF0 gMainWorkspace;
extern u8 gGameStatus[];
extern u8 gCameraState[];
extern u8 D_080E4E54[];
extern u8 gRoomCounterAdjustTable[];
extern u8 D_084E25C0[];
extern u8 D_084E64DC[];
s32 stepDelayTimer(void *, void *);
void startEffectTimer(void *, u32, u32);
void *spawnEntity(u32, u32, u32, u32);
s32 applyAreaEffectBehavior(void *, void *, void *);
void setSpriteScreenPosition(void *, void *);
void spawnVariant2Effect(s32, s32, u32);
void setDirectionVector(void *, u32);
void sub_080C31E0(u32, u32);
static inline u8 *inline_fn(u8 *arg0)
{
  return arg0;
}

inline static u8 *inline_fn2(u8 *arg0)
{
  return arg0 + 4;
}

void sub_0807D7FC(void *arg0)
{
  u8 *s;
  u8 *p4;
  u8 *p8;
  int new_var5;
  u8 *v38;
  u32 new_var2;
  unsigned int new_var8;
  u8 *p5;
  u8 *new_var7;
  u8 *new_var3;
  u32 *new_var6;
  u8 *g;
  u8 *r6;
  u8 *new_var4;
  u8 *dEnd;
  s32 idx;
  s32 delta;
  s32 timer;
  void *other;
  void *other_gc;
  s32 *temp;
  s = (u8 *) arg0;
  other = *((u8 **) (s + 0x6C)); p4=(u8 *)other;
  do
  {
    do
    {
      p8 = inline_fn2(p4);
    }
    while (0);
  }
  while (0);
  { v38 = *((u8 **) (s + 0x38)); }
  p5 = p8;
  g = gGameStatus;
  if (applyAreaEffectBehavior(s, v38, p5) != 0)
  {
    return;
  }
  new_var7 = p5 + 0x10;
  timer = ++(*((s32 *) new_var7));
  setDirectionVector(p5, (u8) timer);
  {
    u8 *base = (u8 *)&gMainWorkspace;
    s32 sign = (gMainWorkspace.f1738 & 0x10) ? 0x180000 : (s32)0xFFE80000;
    s32 step = (*(s32 *)(p5 + 0xC) << 3) + (s32)0xFFD80000;
    s32 d;
    d = *(s32 *)(base + 0x1728) + sign - *(s32 *)(p4 + 4);
    if (d < 0) d += 31;
    *(s32 *)(p4 + 4) += d >> 5;
    d = *(s32 *)(base + 0x172C) + step - *(s32 *)(p5 + 4);
    if (d < 0) d += 31;
    *(s32 *)(p5 + 4) += d >> 5;
  }
  new_var8 = 0x10;
  if (gMainWorkspace.f24 != 0)
  {
    if (gMainWorkspace.f2A & (*((u16 *) (gGameStatus + 0x3BC))))
    {
      r6 = (p8 + 0x1C);
      if (0 != (*((u32 *) (p8 + 0x54))))
      {
        timer = (*((u32 *) (p8 + 0x54))) - 1; goto dec;
      }
      do { startEffectTimer(r6, 0, (u32) D_084E64DC); } while (0);
      *((u32 *) (p8 + 0x54)) = 0x20;
    }
    else
    {
      r6 = p4 + 0x20;
    }
  }
  else
  {
    new_var5 = 0x146E;
    if (!((*((u16 *) (gCameraState + new_var5))) & (*((u16 *) (g + 0x3BC)))))
    {
      r6 = p4 + 0x20;
    }
    else
    {
      r6 = p8 + 0x1C;
      if ((*((u32 *) (p8 + 0x54))) != 0)
      {
        timer = (*((u32 *) (p8 + 0x54))) - 1; goto dec;
      }
      startEffectTimer(r6, 0, (u32) D_084E64DC);
      *((u32 *) (p8 + 0x54)) = 0x20;
    }
  }
  if ((*((u32 *) (p8 + 0x54))) == 0)
  {
    goto skip;
  }
  dEnd = (u8 *) (&gMainWorkspace);
  other_gc = (void *) (*((u32 *) (p8 + 0x54))); timer = (u32) other_gc - 1;
dec:

  *((u32 *) (p8 + 0x54)) = timer;
  if (timer == 0xF)
  {
    other = spawnEntity(*((u32 *) (s + 0x28)), 0x5A, 0x0A, 0x12);
    new_var6 = &(*((u32 *) p5));
    if (other != NULL)
    {
      s32 timer_a1;
      other_gc = other;
      *((u32 *) (((u8 *) other_gc) + 0x7C)) = *new_var6;
      other = NULL;
      *((u32 *) inline_fn(((u8 *) other_gc) + 0x8C)) = *((u32 *) (p5 + 4));
      {
        u32 *scorePtr = (u32 *)(g + 0x2CC);
        u8 *effectTable = gRoomCounterAdjustTable;
        timer_a1 = (((*((u8 *) (g + 0x304))) - 1) * 12) + ((idx = (*((u8 *) (g + 0x305))) - 1) * 120);
        *scorePtr -= *((u32 *) (inline_fn2(effectTable) + timer_a1));
      }
    }
  }
  skip:
  if ((*((s32 *) p5)) > (*((s32 *) (dEnd + 0x1728))))
  {
    *((u16 *) (v38 + 2)) |= new_var8;
  }
  else
  {
    *((u16 *) (v38 + 2)) &= 0xFFEF;
  }

  if (stepDelayTimer(r6, v38) == 0)
  {
    startEffectTimer(r6, 0, (u32) D_084E25C0);
  }
  new_var2 = (u32) s;
  setSpriteScreenPosition(v38, p5);
  if ((*((u8 *) (dEnd + 0x14ED))) == 0x85)
  {
    return;
  }
  spawnVariant2Effect(*((s32 *) p5), *((s32 *) inline_fn2(p5)), 0);
  sub_080C31E0(new_var2, *((u32 *) (s + 0x24)));
}
