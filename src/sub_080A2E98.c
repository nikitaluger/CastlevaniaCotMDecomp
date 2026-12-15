extern void sub_08014588(void *, void *);
extern u8 D_08101B70[];
extern u8 D_08101BC8[];
struct Idx
{
  u8 pad[2];
  u16 val;
};
void sub_080A2E98(void *arg0, void *arg1, u8 *arg2)
{
  s32 new_var[2];
  s32 r6;
  s32 v;
  s32 idx;
  u8 *new_var2;
  s32 off;
  u32 *p;
  u32 base;
  u16 val;
  struct Idx *e;
  s16 new_var3;
  new_var[0] = 0;
  new_var[1] = 0;
  r6 = 0;
  p = *((u32 **) (((u8 *) arg0) + 8));
  new_var3 = *((s16 *) (((u8 *) arg0) + 0x0E));
  idx = new_var3 + (*((u8 *) (((u8 *) arg0) + 1)));
  base = *p;
  off = idx * 4;
  e = (struct Idx *) ((off + base) - 4);
  val = e->val;
  v = 0x0B;
  v = ((s32) val) - v;
  switch (v)
  {
    case 0:
      new_var[0] = 1;
      break;

    case 1:
      new_var[0] = 2;
      new_var[1] = 0;
      if (0)
    {
    }
      r6 = 5;
      break;

    case 5:
      new_var[0] = 2;
      new_var[1] = 1;
      r6 = 5;
      break;

    case 9:
      new_var[0] = 2;
      break;

    case 13:

    case 14:
      new_var[0] = 3;
      break;

    case 17:
      new_var[1] = 2;
      r6 = 5;
      break;

    case 19:
      if (1)
    {
      new_var[1] = 3;
    }
      r6 = 5;
      break;

    case 22:
      new_var[0] = 4;
      new_var[1] = 4;
      r6 = 5;
      break;

    case 25:
      new_var[1] = (new_var[0] = 5);
      r6 = 5;
      break;

    case 28:

    case 31:
      new_var[0] = 6;
      new_var[1] = 6;
      r6 = 5;
      break;

    case 34:
      new_var[0] = 7;
      break;

    case 37:
      new_var[0] = 8;
      break;

    case 40:
      new_var[0] = 9;
      break;

    case 42:
      new_var[0] = 10;
      break;

  }

  do
  {
    sub_08014588(arg1, D_08101B70 + (new_var[0] * 8));
  }
  while (0);
  sub_08014588(arg2, new_var2 = D_08101BC8 + (new_var[1] * 8));
  arg2[1] = r6;
}
