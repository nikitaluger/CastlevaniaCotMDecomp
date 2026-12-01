typedef struct 
{
  u32 unk_00[0x2B];
  u32 unk_AC;
  u32 unk_B0[0xC];
  u32 unk_38;
  u32 unk_3C;
  u32 unk_4C;
  u8 unk_2A;
  u32 unk_24;
} Entity;
extern void sub_0800355C(u32 a);
extern void sub_0800168C(void *a, u32 b, u32 c, u32 d);
extern volatile long sub_08014288(void *a, u32 b);
extern void sub_08097D18(void *a, u32 b, u32 c);
extern void sub_08097EB4(u32 a);
extern u32 sub_08016190(volatile long long a);
extern void sub_080C31E0(void *a, u32 b);
inline static int inline_fn(unsigned char arg0, int arg1)
{
  return arg0 + arg1;
}

void sub_080B9930(Entity *obj)
{
  u32 sl = (u32) obj;
  unsigned long long r6;
  u32 r7;
  u8 *ptr;
  volatile int arg2;
  u32 temp;
    u32 __repair_temp_2;
  temp = *((u32 *) (((u8 *) obj) + 0xAC));
  if (sl == 0)
  {
    return;
  }
  r7 = temp;
  sub_0800355C(r7);
  r7 = (u32) obj;
  *((u32 *) inline_fn(r7, 0x38)) = sl;
  sub_0800168C((void *) r7, 0, 0xD8, 0);
  if ((*((u32 *) inline_fn(r7, 0x3C))) == 0)
  {
    return;
  }
  sub_0800168C((void *) r7, 0, 0x38, 1);
  if ((*((u32 *) inline_fn(r7, 0x4C))) == 0)
  {
    return;
  }
  ptr = ((u8 *) sl) + 0x2A;
  *ptr &= 0xBF;
  r6 = *((u32 *) inline_fn(r7, 0x3C));
  temp = inline_fn(r6, 0x48);
  arg2 = 0x01D30810;
  __repair_temp_2 = *((u32 *) (r7 + 0x4C));
  sub_08014288((void *) r7, r6);
  sub_08097D18((void *) sl, r6, __repair_temp_2);
  sub_08097EB4(0xB2B80000);
  do
  {
    __repair_temp_2 = sub_08016190(0x2E20080C);
  }
  while (0);
  *((u32 *) inline_fn(r6, 0x28)) = __repair_temp_2;
  if (__repair_temp_2 != 0)
  {
    sub_080C31E0((void *) r7, *((u32 *) inline_fn(r7, 0x24)));
  }
}

