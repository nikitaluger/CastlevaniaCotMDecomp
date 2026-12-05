extern void setAnimationFrame(s32, void *);
extern void startScriptStep(void *, void *, s32);
extern void *spawnBudgetedEffect(s32, s32);
extern s32 getSpriteFacingSign(s32);
extern u8 D_02025FF0[];
extern u32 *gScriptCmdCallbackTable;
struct __rows_script_2
{
  char pad[0x18];
  struct 
  {
    char p0[0x1];
    u8 m1;
  } e[1];
};
struct __rows_D_02025FF0_2
{
  char pad[0x1c];
  struct 
  {
    s16 m0;
  } e[1];
};
typedef struct 
{
  unsigned char pad_0[76];
  short field_4C;
  unsigned char pad_4E[6];
  short field_54;
  unsigned char pad_56[6];
  unsigned short field_5C;
  unsigned char pad_5E[14];
  int field_6C;
  unsigned char pad_70[12];
  short field_7C;
} __repair_record_obj;
void sub_0801E160(void *arg0)
{
  int cmp;
  int flag;
  int __repair_phase_flag;
  s32 __repair_narrow_0;
  u32 *pgMainObjTimerCallbacks;
  u32 *__repair_probe;
  s32 sum;
  u8 *script;
  s32 parent;
  s32 parent_b1;
  u8 *motion;
  u8 *anim;
  u8 *state;
  script = (u8 *) arg0;
  parent = *((s32 *) (script + 0x38));
  motion = *((u8 **) (script + 0x3C));
  anim = motion + 0x34;
  state = motion + 0x48;
  setAnimationFrame(parent, anim);
  do
  {
    if (((*((s16 *) (state + 0x28))) <= 0) && ((*((s16 *) (state + 8))) <= 0))
    {
      u32 *__branch_pgMainObjTimerCallbacks;
      void **slot;
      s32 i;
      slot = (void **) (motion + 0x58);
      for (i = 5; i >= 0; i--)
      {
        if ((*slot) != 0)
        {
          u16 *p;
          p = (u16 *) (((u8 *) (*slot)) + 0x5C);
          *p |= 1;
          *slot = 0;
        }
        slot++;
      }

      {
        __repair_narrow_0 = *((s16 *) (script + 0x22));
        __branch_pgMainObjTimerCallbacks = gScriptCmdCallbackTable;
        ((struct __rows_script_2 *) ((u8 *) arg0))->e[((s16) __repair_narrow_0)].m1 = (__repair_probe = __branch_pgMainObjTimerCallbacks, 0);
      }
      startScriptStep(script + 0x18, script + 0x22, (s32) (*__repair_probe));
      return;
    }
  }
  while (0);
  {
    
    void *obj;
    s32 r5;
    parent_b1 = *((s32 *) (D_02025FF0 + 0x189C));
    if ((parent_b1 / 2) & 1)
    {
      *((s32 *) state) = 0x10000;
    }
    __repair_phase_flag = *((u16 *) (state + 8));
    *((u16 *) (state + 8)) = __repair_phase_flag - 1;
    if (((s16) (*((u16 *) (state + 8)))) >= 0)
    {
      return;
    }
    r5 = 6 - (*((s16 *) (state + 0x28)));
    if ((*((s16 *) (state + 0x2A))) == 0)
    {
      obj = spawnBudgetedEffect(*((s32 *) (D_02025FF0 + 0x1870)), 0x96);
    }
    else
    {
      obj = spawnBudgetedEffect(*((s32 *) (D_02025FF0 + 0x1870)), 0x97);
    }
    sum = state + 0x10;
    *((void **) (sum + (r5 * 4))) = obj;
    if (obj == 0)
    {
      goto fail;
    }
    if ((*((s16 *) (state + 0x2A))) == 0)
    {
      s32 sign;
      sign = getSpriteFacingSign((s32) script);
      if (sign < 0)
      {
        s32 x;
        s32 y;
        s32 tmp;
        s32 tmp2;
        x = *((s16 *) ((((u8 *) D_02025FF0) + 0x2C) + (r5 * 2)));
        y = (&((struct __rows_D_02025FF0_2 *) D_02025FF0)->e[r5])->m0;
        do { do { do { do { do { flag = (x << 16); } while (0); } while (0); } while (0); } while (0); tmp = flag + 0x8000;
        tmp2 = ((0xF0 - y) << 16) + 0x8000;
        flag = tmp < 0;
        if (flag)
        {
          tmp += 0xFFFF;
        }
        __repair_narrow_0 = (s16) (tmp >> 16);
        ((__repair_record_obj *) obj)->field_4C = ((s16) __repair_narrow_0);
        cmp = tmp2 < 0;
        if (cmp)
        {
          tmp2 += 0xFFFF;
        }
        ((__repair_record_obj *) obj)->field_54 = (s16) (tmp2 >> 16); } while (0);
      }
      else
      {
        s32 x;
        s32 y;
        s32 tmp;
        s32 tmp2;
        x = (*(&((struct __rows_D_02025FF0_2 *) D_02025FF0)->e[r5])).m0;
        cmp = *((s16 *) ((((u8 *) D_02025FF0) + 0x2C) + (r5 * 2)));
        y = cmp;
        do { do { do { tmp = (x << 16) + 0x8000; } while (0); } while (0); } while (0);
        tmp2 = ((0xF0 - y) << 16) + 0x8000;
        if (tmp < 0)
        {
          tmp += 0xFFFF;
        }
        flag = (s16) ((tmp >> 11) >> 5);
        ((__repair_record_obj *) obj)->field_4C = flag;
        if (tmp2 < 0)
        {
          tmp2 += 0xFFFF;
        }
        ((__repair_record_obj *) obj)->field_54 = (s16) (tmp2 >>= 16);
      }
    }
    else
    {
      s32 sign;
      sign = getSpriteFacingSign((s32) ((u8 *) arg0));
      (void) sign;
    }
    ((__repair_record_obj *) obj)->field_7C = (s16) r5;
    ((__repair_record_obj *) obj)->field_5C = 0x10;
    ((__repair_record_obj *) obj)->field_6C = (s32) arg0;
    *((u16 *) (state + 8)) = 10;
    *((s16 *) (state + 0x28)) = (*((s16 *) (state + 0x28))) - 1;
    if ((*((s16 *) (state + 0x28))) == 0)
    {
do {
      sum = state + 8;
      *((u16 *) sum) = 20;
} while (0);
}
    return;
    fail:
    {
      void **slot;
      s32 i;
      slot = (void **) (motion + 0x58);
      for (i = 5; i >= 0; i--)
      {
        do
        {
          do
          {
            if ((*slot) != 0)
            {
              u16 *p;
              p = (u16 *) (((u8 *) (*slot)) + 0x5C);
              *p |= 1;
              *slot = 0;
            }
          }
          while (0);
        }
        while (0);
        slot++;
      }

      {
        u16 step;
        step = *((s16 *) (script + 0x22));
        ((struct __rows_script_2 *) script)->e[step].m1 = 0;
      }
      pgMainObjTimerCallbacks = gScriptCmdCallbackTable;
      startScriptStep(script + 0x18, script + 0x22, (s32) (*pgMainObjTimerCallbacks));
    }

  }
}

