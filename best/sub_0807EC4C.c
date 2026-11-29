s32 applyAreaEffectBehavior(void *);
void sub_0807EC4C(void *self)
{
  u8 *s;
  u8 *comp = *((u8 **) (((u8 *) self) + 0x6C));
  u8 *ctx = comp + 4;
  s32 stateObj = *((s32 *) (((u8 *) self) + 0x38));
  volatile short action = applyAreaEffectBehavior(self);
  if (action == 0)
  {
    return;
  }
}

