char applyAreaEffectBehavior(void *);
void sub_0807D278(void *self)
{
  u8 *s = (u8 *) self;
  u8 *comp = *((u8 **) (s + 0x6C));
  u8 *ctx = comp + 4;
  s32 stateObj = *((s32 *) (((u8 *) self) + 0x38));
  volatile unsigned short action = applyAreaEffectBehavior(self);
  if (((unsigned char) action) == ((float) 0))
  {
    return;
  }
}

