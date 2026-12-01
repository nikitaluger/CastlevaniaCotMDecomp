s32 applyAreaEffectBehavior(void *, s32, void *);
struct S_02025FF0
{
  u8 pad0[0x1728];
  s32 field1728;
  u8 pad1[0xC];
  u16 field1738;
};
extern struct S_02025FF0 gMainWorkspace;
extern u8 D_080E5054[];
void sub_0807DF60(void *self)
{
  s32 sum;
  u8 *s = (u8 *) self;
  u8 *comp = *((u8 **) (s + 0x6C));
  u8 *ctx = comp + 4;
  s32 stateObj = *((s32 *) (s + 0x38));
  s32 action = applyAreaEffectBehavior(self, stateObj, ctx);
  if (action != 0)
  {
    return;
  }
  sum = ctx + 0x10;
  *((s32 *) (ctx + 0x10)) = (*((s32 *) (ctx + 0x10))) + 1;
  if ((*((s32 *) (ctx + 0x4c))) != 0)
  {
    do
    {
      sum = ctx + 0x4c;
      if ((*((u8 *) ((*((u8 **) sum)) + 1))) == (*((u8 *) (comp + 0x54))))
      {
        return;
      }
    }
    while (0);
    *((s32 *) (ctx + 0x4c)) = 0;
  }
  {
    s32 v = gMainWorkspace.field1728;
    s32 flags = gMainWorkspace.field1738;
    s32 idx = (((*((s32 *) (ctx + 0x10))) >> 3) >> 4) & 0xF;
    s32 delta = *((s32 *) (D_080E5054 + (idx * 8)));
    volatile char r7 = (flags & 0x10) ? (v - delta) : (v + delta);
    (void) r7;
  }
}

