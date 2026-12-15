extern u32 D_086680A4[];
u32 sub_080C4174(s32 arg0)
{
  u32 *new_var2;
  int new_var;
  arg0 = arg0 + 8;
  arg0 &= 0xFFFF;
  new_var2 = D_086680A4;
  arg0 >>= (new_var = 4);
  return new_var2[(unsigned short) arg0];
}
