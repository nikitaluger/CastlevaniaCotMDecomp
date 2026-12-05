extern s32 probeEntityCollision(s32, s32, s32, s32, s32, void *);
extern s32 divInt32(s32, s32);
void sub_0806AB04(void *arg0, void *arg1, void *arg2, void *arg3)
{
    int record_index;
    int unused_choice;
  void *__repair_vx;
  void *__repair_vy;
  s32 *p88 = (s32 *) (((u8 *) arg2) + 0x88);
  u8 *st = (u8 *) arg3;
  u8 *w = (u8 *) arg2;
  u32 flags = *((u16 *) (((u8 *) arg2) + 0xcc));
  s32 vx = *((s32 *) (st + 8));
  s32 vy = *((s32 *) (st + 0xc));
  s32 probe[5];
  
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
  s32 limit = 0x10000;
  s32 zero = 0;
    u16 upd4;
  *((s32 *) (((u8 *) arg2) + 0x88)) = zero;
  do
  {
    __repair_result_r_1 = probeEntityCollision((*((s32 *) st)) + (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (2 * (*((s32 *) (w + 0x3c)))), vx, vy, 0x1100 | flags, probe);
  }
  while (0);
  if (__repair_result_r_1 == 1)
  {
    vx += probe[1];
    vy += probe[2];
    if ((*((u16 *) probe)) & 8)
    {
      *((s32 *) (((u8 *) arg2) + 0x88)) = __repair_result_r_1;
      *((s32 *) (st + 0xc)) = zero;
 do { *((u16 *) (w + 0xce)) = *((u16 *) probe); } while (0);
    }
  }
  __repair_vy = (void *) vy;
  r_2 = probeEntityCollision((*((s32 *) st)) - (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (2 * (*((s32 *) (w + 0x3c)))), (s32) (__repair_vx = (void *) vx), (s32) __repair_vy, 0x1100 | flags, probe);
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
    __repair_ay_1 = probeEntityCollision((*((s32 *) st)) + off, (*((s32 *) (st + 4))) - (*((s32 *) (w + 0x3c))), (s32) __repair_vx, (s32) __repair_vy, 0x1100 | flags, probe);
    if (__repair_ay_1 == 1)
    {
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
      *((u16 *) (w + 0xce)) |= *((u16 *) probe);
    }
    r_4 = probeEntityCollision((*((s32 *) st)) + (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (*((s32 *) (w + 0x3c))), (s32) __repair_vx, (s32) __repair_vy, 0x1000 | flags, probe);
    if (r_4 == 1)
    {
    s32 copyA[5];
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
      copyA[0] = probe[0];
      copyA[1] = probe[1]; __repair_vy = (void *) (((s32) __repair_vy) + probe[2]); copyA[2] = probe[2];
      copyA[3] = probe[3]; record_index = 4;
      unused_choice = arg0 ? 1 : 2;
      copyA[record_index] = probe[record_index];
      *((u16 *) (w + 0xce)) |= *((u16 *) probe);
    }
    __repair_result_r = probeEntityCollision((*((s32 *) st)) - (*((s32 *) (w + 0x38))), (*((s32 *) (st + 4))) - (*((s32 *) (w + 0x3c))), (s32) __repair_vx, (s32) __repair_vy, 0x1000 | flags, probe);
    if (__repair_result_r == 1)
    {
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      copyB[2] = probe[2];
      copyB[0] = probe[0]; __repair_vx = (void *) (((s32) __repair_vx) + probe[1]); copyB[1] = probe[1];
      copyB[3] = probe[3]; copyB[record_index] = probe[record_index];
      r_5 = *((u16 *) probe); upd4 = *((u16 *) (w + 0xce));
    upd4 |= r_5;
    *((u16 *) (w + 0xce)) = upd4;
    }
    __repair_web_r = probeEntityCollision(*((s32 *) st), *((s32 *) (st + 4)), (s32) __repair_vx, (s32) __repair_vy, 0x1000 | flags, probe);
    if (__repair_web_r == 1)
    {
      __repair_vx = (void *) (((s32) __repair_vx) + probe[1]);
      __repair_vy = (void *) (((s32) __repair_vy) + probe[2]);
      flags = *((u16 *) probe); *((u16 *) (w + 0xce)) |= flags;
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
  if (r_5 < ay)
  {
    r_5 = ay;
  }
  __repair_ay_1_entry = 1;
  if (r_5 > limit)
  {
    do
    {
      __repair_ay_1 = (u8) (__repair_ay_1 << 1);
      r_5 >>= 1;
    }
    while (r_5 > limit);
  }
  {
    struct CollisionWorkspace { u8 pad[0x18A8]; u8 mapIndex; } *gw = (struct CollisionWorkspace *) 0x02025FF0;
    extern u8 gTilemapPages[];
    extern s32 getMapTileAttribute(s32, s32, s32);
    u8 *mapIndexPtr = (u8 *) gw + 0x18A8;
    u8 *pageBase = gTilemapPages;
    s32 *w84 = (s32 *) (w + 0x84);
    s32 divX = divInt32(vx, __repair_ay_1);
    s32 divY = divInt32(vy, __repair_ay_1);
    u8 *page = pageBase + ((u32) *mapIndexPtr << 6);
    extern s32 sub_08007C40(s32, s32, s32);
    s32 attr;
    volatile s32 i;
    *w84 = 0;
    for (i = 1; i <= __repair_ay_1; i++)
    {
      if (i == __repair_ay_1) { divX = 0; divY = 0; }
      *((s32 *) (st + 4)) += divY;
      attr = getMapTileAttribute((s32) page, *((s32 *) st), *((s32 *) (st + 4)));
      if ((attr << 16) == 0)
      {
        attr = sub_08007C40((s32) page, *((s32 *) st) + *((s32 *) (w + 0x38)), *((s32 *) (st + 4)));
        if ((attr << 16) == 0)
        {
          attr = sub_08007C40((s32) page, *((s32 *) st) - *((s32 *) (w + 0x38)), *((s32 *) (st + 4)));
        }
      }
      if ((attr << 16) != 0)
      {
        *((s32 *) (st + 4)) += (s32) 0xFFFF0000;
      }
      attr = sub_08007C40((s32) page, *((s32 *) st), *((s32 *) (st + 4)) + 0x10000);
      if ((attr << 16) == 0)
      {
        attr = sub_08007C40((s32) page, *((s32 *) st), *((s32 *) (st + 4)) + 0x20000);
      }
      attr = sub_08007C40((s32) page, *((s32 *) st) + *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) - (2 * *((s32 *) (w + 0x3c))));
      if ((attr << 16) == 0)
      {
        attr = sub_08007C40((s32) page, *((s32 *) st) - *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) - (2 * *((s32 *) (w + 0x3c))));
      }
      attr = sub_08007C40((s32) page, *((s32 *) st) + *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) + 0x10000);
      if ((attr << 16) == 0)
      {
        attr = sub_08007C40((s32) page, *((s32 *) st) - *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) + 0x10000);
        if ((attr << 16) == 0)
        {
          attr = sub_08007C40((s32) page, *((s32 *) st) + *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) + (s32) 0xFFFF8000);
          if ((attr << 16) == 0)
          {
            attr = sub_08007C40((s32) page, *((s32 *) st) - *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) + (s32) 0xFFFF8000);
          }
        }
      }
      attr = sub_08007C40((s32) page, *((s32 *) st) + *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) + 0x10000 - (2 * *((s32 *) (w + 0x3c))));
      if ((attr << 16) == 0)
      {
        attr = sub_08007C40((s32) page, *((s32 *) st) - *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) + 0x10000 - (2 * *((s32 *) (w + 0x3c))));
        if ((attr << 16) == 0)
        {
          attr = sub_08007C40((s32) page, *((s32 *) st) + *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) - 0x10000 - (2 * *((s32 *) (w + 0x3c))));
          if ((attr << 16) == 0)
          {
            attr = sub_08007C40((s32) page, *((s32 *) st) - *((s32 *) (w + 0x38)), *((s32 *) (st + 4)) - 0x10000 - (2 * *((s32 *) (w + 0x3c))));
          }
        }
      }
      if (*((s32 *) (st + 0x40)) == 1) { *((s32 *) (st + 4)) &= (s32) 0xFFFF0000; }
      if (*((s32 *) (w + 0x40)) != 0) { (*w84)++; }
    }
    divX = divX; divY = divY;
  }
}
