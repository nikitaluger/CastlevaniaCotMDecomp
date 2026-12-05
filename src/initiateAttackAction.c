extern void setAnimationFrame(void *a, void *b, s32 c, s32 d);
extern s32 scaleByRandom(s32 a);
extern s32 getSpriteFacingSign(void *a);
typedef void (*Fn)(void *, void *, s32);
/* Sets animation frame 13 on the actor's sprite, then either randomizes a timer/value for a new attack or, if already active, applies movement velocity based on facing direction. */ void initiateAttackAction(u8 *actor)
{
  void *sprite;
  u8 *data;
  u8 *anim;
  u8 *state;
  sprite = *((void **) (actor + 0x38));
  data = *((u8 **) (actor + 0x3C));
  anim = data + 0x34;
  state = data + 0x48;
  setAnimationFrame(sprite, anim, 0xD, 0);
  *((s32 *) (data + 0x10)) = 0;
  if ((*((u8 *) anim)) & 2)
  {
    if ((*((s16 *) (state + 2))) == 0)
    {
      s32 value = scaleByRandom(0x97) + 0x1E;
      s32 zero = 0;
      *((s16 *) (state + 4)) = value | zero;
      *((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x17)) = zero;
      ((Fn) (*((void **) 0x08671BD8)))(actor + 0x18, actor + 0x22, 0);
    }
    else
    {
      if (getSpriteFacingSign(sprite) > 0)
      {
        *((s32 *) (data + 0x10)) = 0xFFFEA000;
      }
      else
      {
        *((s32 *) (data + 0x10)) = 0x16000;
      }
      *((s32 *) (data + 0x14)) = 0xFFFE0000;
      *((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19)) = 0;
      ((Fn) (*((void **) 0x08671BD0)))(actor + 0x18, actor + 0x22, 1);
    }
  }
}
