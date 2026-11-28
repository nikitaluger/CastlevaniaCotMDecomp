extern u32 D_080DEA88[];
extern u32 D_080E0558[];
extern u32 D_040000D4;
void postDisplaySprite(s32, u32, u32, u32, s32);
inline static u8 *inline_fn()
{
  return (u8 *) D_080DEA88;
}

void sub_08071BE0(void *arg0)
{
  u8 *work = (u8 *) 0x02025FF0;
  u32 *dst = (u32 *) (work + 0x1800);
  u32 *src = (u32 *) (work + 0x1804);
  s32 prev = *src;
  s32 idx;
  s32 cnt;
  u32 *pp;
  u32 *__repair_phase_pp;
  u32 val;
  u32 *objp;
  u8 *obj;
  u8 *__repair_phase_obj;
  u8 b;
  u32 temp;
  *dst = prev;
  *src = 0xFFFF;
  if (prev != 0xFFFF)
  {
    u32 *e = (u32 *) (inline_fn() + (prev * 20));
    postDisplaySprite(1, e[0], e[1], e[2], 0x10);
  }
  idx = 12;
  pp = (u32 *) (work + 0x1838);
  if ((*pp) == 0)
  {
    do
    {
      pp -= 1;
      idx -= 1;
    }
    while ((*pp) == 0);
  }
  cnt = idx;
  idx -= 1;
  __repair_phase_pp = (void *) ((u32 *) (work + 0x1808)); __repair_phase_pp = (void *) (((char *) __repair_phase_pp) + ((s32) idx));
  while ((*__repair_phase_pp) == 0)
  {
    if (idx < 0)
    {
      goto loop_goto_end_1;
    }
    __repair_phase_pp -= 1;
    idx -= 1;
  }

  loop_goto_end_1:
  ;

  ;
  if (idx < 0)
  {
    temp = D_080E0558[cnt * 2];
    D_040000D4 = temp;
  }
  else
  {
    val = (*((u32 *) (work + 0x183C))) + D_080E0558[(cnt * 2) + 1];
    *((u32 *) (work + 0x183C)) = val;
    if ((val & 0x100) != 0)
    {
      val &= 0xFF;
      val = val;
    }
  }
  {
    u32 *c = (u32 *) (work + 0x1840);
    s32 v = (*c) - 1;
    *c = v;
    if (v == 0)
    {
      *((u32 *) (work + 0x183C)) = v;
    }
    if ((*((u32 *) (((u8 *) (*((u32 *) (work + 0x1724)))) + 0x8C))) == 0)
    {
      goto tail2;
    }
    if (((*((u32 *) (work + 0x1894))) & 1) == 0)
    {
      goto tail2;
    }
    obj = *((u8 **) (work + 0x171C));
    *obj &= 0xBF;
    tail2:
    __repair_phase_obj = *((u8 **) (work + 0x171C));

    b = *__repair_phase_obj;
    b = b << 6;
    *__repair_phase_obj = b;
  }
  objp = *((u32 **) (work + 0x1780));
  *((u16 *) objp[0x38 / 4]) = *((u16 *) (work + 0x18C2));
}

