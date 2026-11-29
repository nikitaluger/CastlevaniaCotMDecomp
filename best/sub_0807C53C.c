s32 applyAreaEffectBehavior(void *);
void sub_0807C53C(void *self)
{
  u8 *s = (u8 *) self;
  u8 *comp = *((u8 **) (s + 0x6C));
  u8 *ctx = comp + 4;
  s32 stateObj = *((s32 *) (s + 0x38));
  unsigned short action = applyAreaEffectBehavior(self);
  if (((float) action) == (((float) action) * 0))
  {
    return;
  }
}

