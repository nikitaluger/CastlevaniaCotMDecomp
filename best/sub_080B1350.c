extern void applyDirectionNudge(void *, void *);
extern s32 sub_080B318C(void *);
extern void sub_080B317C(s32);
extern void sub_080B2FFC(s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gMenuScriptCallback[];

void sub_080B1350(void *actor)
{
  u8 *self = (u8 *) actor;
  s32 flag = 0;
  u8 *state = *((u8 **) (self + 0x3C));
  u8 *p48 = state + 0x48;
  u8 *script = *((u8 **) (self + 0x4C));
  u8 temp;
  applyDirectionNudge(state, script);
  if (sub_080B318C(actor) != 0)
  {
    sub_080B317C((s32) actor);
  }
  p48[5] = (u8) (p48[5] + 1);
  if ((temp = (u8) p48[5]) == 100)
  {
    p48[5] = 0;
    sub_080B2FFC((s32) actor);
  }
  *((s32 *) (state + 0x10)) = ((s32) ((s8) script[0x35])) << 15;
  *((s32 *) (state + 0x14)) = flag;
  if (((s8) script[0x35]) == (-1))
  {
    s32 x = *((s32 *) (state + 8));
    if ((*((s32 *) (state + 8))) > 0x1000000)
    {
      if ((*((s32 *) (state + 0xC))) > 0x1480000)
      {
        *((s32 *) (state + 0x14)) = 0xFFFFC000;
        goto done;
      }
    }
    if ((*((s32 *) (state + 8))) > 0x00FFFFFF)
    {
      goto done;
    }
    if ((*((s32 *) (state + 0xC))) <= 0x0177FFFF)
    {
      goto set4000;
    }
    if ((*((s32 *) (state + 0xC))) <= (0xBC << 11))
    {
      goto done;
    }
    flag = 1;
    goto done;
  }
  else
  {
    s32 x_2 = *((s32 *) (state + 8));
    if ((*((s32 *) (state + 8))) > 0x00FFFFFF)
    {
      goto check100;
    }
    if ((*((s32 *) (state + 0xC))) <= 0x1480000)
    {
      goto check100;
    }
    *((s32 *) (state + 0x14)) = 0xFFFFC000;
    goto done;
    check100:
    if ((*((s32 *) (state + 8))) <= 0x1000000)
    {
      goto done;
    }

    if ((*((s32 *) (state + 0xC))) > 0x0177FFFF)
    {
      goto check178;
    }
    set4000:
    *((s32 *) (state + 0x14)) = 0x4000;

    goto done;
    check178:
    if ((*((s32 *) (state + 0xC))) <= 0x1780000)
    {
      goto done;
    }

    flag = 1;
  }
  done:
  advanceMotion((s32) state, 0);

  if (flag != 0)
  {
    s32 slot = (*((s16 *) (self + 0x22))) * 2;
    *((u8 *) ((slot + ((s32) self)) + 0x17)) = 0;
    {
      u32 **cb = (u32 **) (&gMenuScriptCallback);
      sub_080C31E8(self + 0x18, self + 0x22, 2, (s32) (*cb));
    }
  }
}
