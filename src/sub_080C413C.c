/* identical to sub_080C4174 (matched), with its names changed by decompdecomp */
extern u32 D_086620A4[];
u32 sub_080C413C(s32 arg0)
{
  u32 *new_var2;
  int new_var;
  arg0 = arg0 + 8;
  arg0 &= 0xFFFF;
  new_var2 = D_086620A4;
  arg0 >>= (new_var = 4);
  return new_var2[(unsigned short) arg0];
}
