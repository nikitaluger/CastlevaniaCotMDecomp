volatile unsigned char sub_08000A2C(u32 arg0)
{
  u32 base = 0x02004000;
  u32 new_var;
  u32 *p = (u32 *) (base + (((arg0 << 1) + arg0) << 2));
  *p = base;
  new_var = base;
  return new_var;
}
