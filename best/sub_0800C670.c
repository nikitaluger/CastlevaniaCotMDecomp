extern void drawHudValue(u8 arg0, u16 arg1);
extern void invokeScriptStep(void *arg0, void *arg1, s32 arg2);
extern void sub_080C31E0(void *arg0, void *arg1);
extern u8 gCameraState[];
extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern s32 gScriptCallbackTable;
inline static u8 and0F(u8 b)
{
  u32 m = 0x0F;
  m &= b;
  return (u8) m;
}

void sub_0800C670(u8 *arg0)
{
  s32 k2 = 4;
  u16 *new_var2;
  u8 *p4 = gGameStatus;
  u16 *new_var;
  {
    u8 *base = gCameraState;
    u16 *pw = (u16 *) (base + 0x1470);
    u32 m1;
    u32 m2;
    u32 m3;
    u16 v;
    u16 r;
    u8 *p94;
    u8 *q;
    u16 temp;
    temp = *pw;
    m1 = 0xC0;
    new_var2 = pw;
    v = temp;
    m1 &= v;
    if (m1 != 0)
    {
      do
      {
        m2 = 0x40;
        m2 &= v;
        p94 = p4;
        p94 += 0x94;
        if (m2 != 0)
        {
          *p94 = (*p94) - 1;
        }
        r = *new_var2;
        m3 = 0x80;
        m3 &= r;
        if (m3 != 0)
        {
          *p94 = (*p94) + 1;
        }
        q = p94;
      }
      while (0);
      if ((*q) == 0x10)
      {
        *q = 0;
      }
      if ((*q) == 0xFF)
      {
        *q = 0x0F;
      }
      drawHudValue(*p94, 0x13);
    }
  }
  {
    u8 *base_2 = gCameraState;
    u16 *pw_2 = (u16 *) (base_2 + 0x1470);
    u32 m1_2;
    u32 m2_2;
    u32 m3_2;
    u16 v_2;
    u16 r_2;
    u8 *p95;
    u8 *q_2;
    v_2 = *pw_2;
    m1_2 = 0x30;
    m1_2 &= v_2;
    new_var = pw_2;
    if (m1_2 != 0)
    {
      do
      {
        m2_2 = 0x20;
        new_var2 = new_var;
        m2_2 &= v_2;
        p95 = p4;
        p95 += 0x95;
        if (m2_2 != 0)
        {
          *p95 = (*p95) - 1;
        }
        r_2 = *new_var2;
        m3_2 = 0x10;
        m3_2 &= r_2;
        if (m3_2 != 0)
        {
          *p95 = (*p95) + 1;
        }
        q_2 = p95;
      }
      while (0);
      if ((*q_2) == 0x80)
      {
        *q_2 = 0;
      }
      if ((*q_2) == 0xFF)
      {
        *q_2 = 0x7F;
      }
      drawHudValue(*p95, 0x33);
    }
  }
  {
    u8 *base_3 = gCameraState;
    u16 *pw_3 = (u16 *) (base_3 + 0x1470);
    u32 m1_3;
    u32 m2_3;
    u32 m3_3;
    u16 v_3;
    u16 r_3;
    u8 *pf;
    v_3 = *pw_3;
    m1_3 = 0xC0 << 2;
    m1_3 &= v_3;
    if (m1_3 != 0)
    {
      r_3 = *pw_3;
      m2_3 = 0x80 << 2;
      m2_3 &= r_3;
      pf = gMainWorkspace;
      if (m2_3 != 0)
      {
        *pf = (*pf) - 1;
      }
      r_3 = *pw_3;
      m3_3 = 0x80 << 1;
      m3_3 &= r_3;
      if (m3_3 != 0)
      {
        if (v_3)
        {
          *pf = (*pf) + 1;
        }
        else
        {
          *pf = (*pf) + 1;
        }
      }
      *pf = and0F(*pf);
      drawHudValue(*pf, 0x53);
    }
  }
  {
    u8 *base_4 = gCameraState;
    u16 *pw_4 = (u16 *) (base_4 + 0x1470);
    u32 m1_4;
    u16 v_4;
    u16 *p8c;
    s32 c;
    v_4 = *pw_4;
    m1_4 = 0x04;
    m1_4 &= v_4;
    if (m1_4 != 0)
    {
      p8c = (u16 *) (p4 + 0x8C);
      c = (*p8c) + 1;
      *p8c = c;
      if (((s16) c) > k2)
      {
        *p8c = 0;
      }
      drawHudValue(*((u8 *) p8c), 0x73);
    }
  }
  {
    u8 *base_5 = gCameraState;
    u16 *pw_5 = (u16 *) (base_5 + 0x146C);
    u32 m1_5;
    u16 v_5;
    u8 *pf_2;
    u8 t;
    s32 zero;
    s16 idx;
    u8 *p18;
    s32 *fp;
    v_5 = *pw_5;
    m1_5 = 0x09;
    m1_5 &= v_5;
    if (m1_5 != 0)
    {
      pf_2 = gMainWorkspace;
      t = *pf_2;
      zero = 0;
      *pf_2 = t;
      idx = *((s16 *) (arg0 + 0x22));
      *((arg0 + (idx * 2)) + 0x19) = zero;
      fp = (s32 *) 0x08671BB0;
      p18 = arg0 + 0x18;
      invokeScriptStep(p18, arg0 + 0x22, *fp);
      idx = *((s16 *) (arg0 + 0x22));
      *((arg0 + (idx * 2)) + 0x19) = (*((arg0 + (idx * 2)) + 0x19)) + 1;
      idx = *((s16 *) (arg0 + 0x22));
      p18 += idx * 2;
      {
        u8 c_2 = *p18;
        sub_080C31E0(arg0, *((void **) ((*((u32 *) (arg0 + 0x14))) + ((c_2 & 0xFFFFFFFFu) * 4))));
      }
    }
  }
}
