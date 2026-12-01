extern s32 probeEntityCollision(s32, s32, s32, s32, s32, void *);
extern s32 divInt32(s32, s32);
void sub_0806AB04(void *arg0, void *arg1, void *arg2, void *arg3)
{
  void *__repair_vx;
  void *__repair_vy;
  void *__repair_flags;
  s32 *p88 = (s32 *) (((u8 *) arg2) + 0x88);
  u8 *st = (u8 *) arg3;
  u8 *w = (u8 *) arg2;
  s32 vx = *((s32 *) (st + 8));
  u16 flags = *((u16 *) (((u8 *) arg2) + 0xcc));
  s32 vy = *((s32 *) (st + 0xc));
  s32 probe[5];
  s32 copyA[5];
  s32 copyB[5];
  s32 r_1;
s32 __repair_result_r_1;
  s32 r_2;
  s32 r_3;
  s32 r_4;
  s32 r_5;
  s32 __repair_result_r;
  s32 off;
  s32 ay;
  s32 __repair_ay_1;
  s32 __repair_ay_1_entry;
  s32 limit;
  *((s32 *) (((u8 *) arg2) + 0x88)) = 0;
  __repair_flags = (void *) flags;
  do
  {
    __repair_result_r_1 = probeEntityCollision((*((s32 *) st)) + (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (2 * (*((s32 *) (w + 0x3c)))), vx, vy, 0x1100 | ((s32) __repair_flags), probe);
  }
  while (0);
  if (__repair_result_r_1 == 1)
  {
    vx += probe[1];
    vy += probe[2];
    if ((*((u16 *) probe)) & 8)
    {
      *((s32 *) (((u8 *) arg2) + 0x88)) = __repair_result_r_1;
      *((s32 *) (st + 0xc)) = 0;
 do { *((u16 *) (w + 0xce)) = *((u16 *) probe); } while (0);
    }
  }
  __repair_vy = (void *) vy;
  r_2 = probeEntityCollision((*((s32 *) st)) - (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (2 * (*((s32 *) (w + 0x3c)))), (s32) (__repair_vx = (void *) vx), (s32) __repair_vy, 0x1100 | ((s32) __repair_flags), probe);
  if (r_2 == 1)
  {
    __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
    __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
    if ((*((u16 *) probe)) & 8)
    {
do {
      *((s32 *) (((u8 *) arg2) + 0x88)) = r_2;
      *((s32 *) (st + 0xc)) = 0;
      r_1 = *((u16 *) probe); *((u16 *) (w + 0xce)) |= r_1;
} while (0);
}
  }
  if (__repair_vx != 0)
  {
    s32 __repair_web_r;
    off = *((s32 *) (w + 0x38));
    if ((((s32) __repair_vx) + 1) <= 0)
    {
      off = -off;
    }
    r_3 = probeEntityCollision((*((s32 *) st)) + off, (*((s32 *) (st + 4))) - (*((s32 *) (w + 0x3c))), (s32) __repair_vx, (s32) __repair_vy, 0x1100 | ((s32) __repair_flags), probe);
    if (r_3 == 1)
    {
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      *((u16 *) (w + 0xce)) |= *((u16 *) probe);
    }
    r_4 = probeEntityCollision((*((s32 *) st)) + (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (*((s32 *) (w + 0x3c))), (s32) __repair_vx, (s32) __repair_vy, 0x1000 | ((s32) __repair_flags), probe);
    if (r_4 == 1)
    {
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      copyA[0] = probe[0];
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]); copyA[1] = probe[1]; copyA[2] = probe[2];
      copyA[3] = probe[3]; copyA[4] = probe[4];
      *((u16 *) (w + 0xce)) |= *((u16 *) probe);
    }
    __repair_result_r = probeEntityCollision((*((s32 *) st)) - (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (*((s32 *) (w + 0x3c))), (s32) __repair_vx, (s32) __repair_vy, 0x1000 | ((s32) __repair_flags), probe);
    if (__repair_result_r == 1)
    {
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      copyB[0] = probe[0]; copyB[1] = probe[1]; copyB[2] = probe[2];
      copyB[3] = probe[3]; copyB[4] = probe[4];
      r_5 = *((u16 *) probe); *((u16 *) (w + 0xce)) |= r_5;
    }
    __repair_web_r = probeEntityCollision(*((s32 *) st), *((s32 *) (st + 4)), (s32) __repair_vx, (s32) __repair_vy, 0x1000 | ((s32) __repair_flags), probe);
    if (__repair_web_r == 1)
    {
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      __repair_flags = (void *) *((u16 *) probe); *((u16 *) (w + 0xce)) |= (u32) __repair_flags;
    }
  }
  r_5 = (s32) __repair_vx;
  if (r_5 < 0)
  {
    r_5 = -r_5;
  }
  ay = vy;
  if (ay < 0)
  {
    ay = -ay;
  }
  if (ay < r_5)
  {
    r_5 = ay;
  }
  __repair_ay_1_entry = 1;
  limit = 0x10000;
  if (r_5 > limit)
  {
    do
    {
      __repair_ay_1 = (u8) (__repair_ay_1 << 1);
      r_5 >>= 1;
    }
    while (r_5 > limit);
  }
  divInt32(vx, __repair_ay_1);
  divInt32(vy, __repair_ay_1);
}
