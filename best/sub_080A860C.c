extern void sub_080A845C(u32 a, u8 *obj);
extern s32 sub_080147A4(s32 a, s32 b, s32 c);
typedef s32 (*TrigFn)(s32);
void sub_080A860C(u32 arg0, u8 *obj)
{
  u32 *dummy_unused;
  u32 *tf;
  s32 v;
  s32 t;
  s32 ang;
  s32 a1;
  s32 a2;
  if ((*((u8 *) (obj + 0xD8))) == 0)
  {
    s32 __repair_web_t;
    v = *((s32 *) (obj + 0xC0));
    *((s32 *) (obj + 0xC8)) += *((s32 *) (obj + 0xD0));
    __repair_web_t = *((s32 *) (obj + 0xCC));
    if ((*((s32 *) (obj + 0xC8))) > __repair_web_t)
    {
      *((s32 *) (obj + 0xC8)) = __repair_web_t;
    }
    else
      if ((*((s32 *) (obj + 0xC8))) < (-__repair_web_t))
    {
      *((s32 *) (obj + 0xC8)) = -__repair_web_t;
    }
  }
  else
  {
    v = *((s32 *) (obj + 0xC8));
    t = *((s32 *) (obj + 0xD0));
    *((s32 *) (obj + 0xC8)) = v - t;
    if (v < 0)
    {
      if ((*((s32 *) (obj + 0xC8))) > 0)
      {
        *((s32 *) (obj + 0xC8)) = 0;
      }
    }
    else
      if (v > 0)
    {
      if ((*((s32 *) (obj + 0xC8))) < 0)
      {
        *((s32 *) (obj + 0xC8)) = 0;
      }
    }
  }
  *((u32 *) (obj + 0xC0)) = ((u32) ((*((s32 *) (obj + 0xC0))) + (*((s32 *) (obj + 0xC8))))) & 0xFFFF;
  tf = (u32 *) 0x08670BFC;
  do { *((s32 *) (obj + 0xA8)) = ((TrigFn) (*tf))((*((s32 *) (obj + 0xC0))) + 0x4000);
  *((s32 *) (obj + 0xAC)) = ((TrigFn) (*tf))(*((s32 *) (obj + 0xC0)));
  if ((*((s32 *) (obj + 0xC8))) > 0)
  {
    ang = (*((s32 *) (obj + 0xC0))) - 0x4000;
  }
  else
  {
    ang = (*((s32 *) (obj + 0xC0))) + 0x4000;
  }
  ang &= 0xFFFF;
  a2 = ((TrigFn) (*((u32 *) 0x08670BFC)))(ang);
  a1 = ((TrigFn) (*tf))(ang + 0x4000);
  t = *((s32 *) (obj + 0xC8));
  if (t < 0)
  {
    t = -t;
  }
  ;
  *((s32 *) (obj + 0xB4)) = (t * a1) >> 10; } while (0);
  a1 = *((s32 *) (obj + 0xC8));
  if (a1 < 0)
  {
    a1 = -a1;
  }
  *((s32 *) (obj + 0xB8)) = (a1 * a2) >> 10;
  sub_080A845C(arg0, obj);
  do
  {
    if ((*((u8 *) (obj + 0xD8))) == 0)
    {
      if ((*((s32 *) (obj + 0xC8))) > 0)
      {
        if (sub_080147A4(v, *((s32 *) (obj + 0xC0)), *((s32 *) (obj + 0xC4))) != 0)
        {
          *((u8 *) (obj + 0xD8)) = 1;
        }
      }
      else
        if ((*((s32 *) (obj + 0xC8))) < 0)
      {
        if (sub_080147A4(*((s32 *) (obj + 0xC0)), v, *((s32 *) (obj + 0xC4))) != 0)
        {
          *((u8 *) (obj + 0xD8)) = 1;
        }
      }
    }
  }
  while (0);
}

