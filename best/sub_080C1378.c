struct Entry
{
  u8 flags;
  u8 pad[0x14];
  u8 field_15;
  u8 pad2[0x3A];
};
struct S
{
  u8 pad0[8];
  u8 count;
  u8 pad9[0x23];
  struct Entry *ptr;
  u8 pad30[4];
  u32 magic;
};
inline static u32 flagBit(u8 f)
{
  return f & 0x80;
}

void sub_080C1378(struct S *arg0, u16 arg1, u8 arg2)
{
  int arg1_flag;
  if (arg0->magic == 0x68736D53)
  {
    s32 count;
    struct Entry *p;
    u32 mask;
    arg0->magic++;
    p = arg0->ptr;
    count = arg0->count;
    mask = 1;
    if (count > 0)
    {
      do
      {
        do
        {
          arg1_flag = mask & arg1;
        }
        while (0);
        if (arg1_flag)
        {
          if (flagBit(p->flags) != 0)
          {
            p->field_15 = arg2;
            p->flags |= 3;
          }
        }
        do
        {
          do
          {
            do
            {
              count--;
            }
            while (0);
          }
          while (0);
        }
        while (0);
        p++;
        mask <<= 1;
      }
      while (count > 0);
    }
    arg0->magic = 0x68736D53;
  }
}

