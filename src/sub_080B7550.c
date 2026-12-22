extern u8 D_02021E90[];
extern u8 D_02025FF0[];
inline static u32 inline_fn(int arg0, int arg1)
{
  return arg0 & arg1;
}

inline static u32 inline_fn2(u32 arg0)
{
  return arg0 >> 16;
}

void sub_080B7550(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  u8 *pb;
  int new_var;
  u32 idx;
  u8 *temp2;
  if (arg0 == 0)
  {
    u8 *p;
    u32 o;
    p = D_02021E90;
    o = 0x97;
    o <<= 5;
    new_var = (*((u16 *) (p + o))) | 0x2000;
    *((u16 *) (p + o)) = new_var;
    return;
  }
  {
    u8 *p_2;
    u32 o_2;
    u32 temp;
    p_2 = D_02021E90;
    o_2 = 0x97;
    o_2 <<= 5;
    *((u16 *) (p_2 + o_2)) &= 0xDFFF;
    pb = D_02025FF0;
    pb += 0x18A8;
    idx = (((u32) (*pb)) + 1) * 0x40;
    temp2 = (p_2 + o_2) - 0x68;
    o_2 = arg1 - inline_fn((*((u32 *) (temp2 + idx))) + 0x8000, 0xFFFF0000);
    temp = (unsigned long) inline_fn2(o_2);
    *((u16 *) (p_2 + 0x1314)) = temp;
    idx = (((long) ((u32) (*pb))) + 1) * 0x40;
    idx = arg2 - inline_fn((*((u32 *) ((D_02021E90 + 0x127C) + idx))) + 0xFFFF8000, 0xFFFF0000);
    *((u16 *) (p_2 + 0x1316)) = inline_fn2(idx);
    *((u32 *) (p_2 + 0x1308)) = arg3;
    *((u32 *) (p_2 + 0x130C)) = arg3;
    *((u16 *) (p_2 + 0x1318)) = arg4;
  }
}
