struct GameState
{
  u8 unk0[0x10];
  u32 mode;
};
struct Ent
{
  u8 _0[4];
  u16 f04;
  u8 _06[8];
  u16 f0e;
  u8 _10[0x20];
  u16 f30;
};
extern struct GameState gMainWorkspace;
extern u8 gGameStatus[];
extern u8 D_080DFC84[];
extern short divInt32(s32, u16);
extern struct Ent *hitTestEntities(struct Ent *);
extern u16 sub_0806D5C4(u16, u16);
u16 sub_0806BCD8(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3)
{
  s32 sentinel_const1 = 1;
    u16 ret;
  u8 * volatile a0 = arg0;
  s32 sentinel_const0 = 1;
  u8 * volatile gs = gGameStatus;
  volatile s32 a = 0;
  volatile s32 e = 0;
  volatile s32 c = 0;
  volatile s32 d = 0;
  u8 *tbl = D_080DFC84;
  u8 *gw = (u8 *) (&gMainWorkspace);
  volatile s32 acc = 0;
  u32 *p;
  u32 *saved;
  u32 *cnt;
  u32 *q;
  u32 *cnt2;
  u32 off;
  struct Ent *hit;
  volatile s32 b = 0;
  s32 hf;
  if ((*gw) == ((float) 3))
  {
    ret = 0; goto done;
  }
  if ((*((u32 *) (arg2 + 0x8c))) != 0)
  {
    do
    {
      ret = 0; goto done;
    }
    while (0);
  }
  saved = (u32 *) (arg2 + 0x9c);
  if ((*saved) == 2)
  {
    p = (u32 *) (arg2 + 0xa8);
    *p += divInt32(*((u32 *) (gs + 0x2c8)), 0x1770);
    cnt = (u32 *) (arg2 + 0xa4);
    if ((++(*cnt)) > 0x3b)
    {
      *cnt = a;
      c = (*p) >> 16;
      *p &= 0xffff;
      d = 1 & (~((*((u16 *) (arg1 + 2))) >> 4));
      *((u32 *) (arg2 + 0x94)) = a;
      *((u32 *) (arg2 + 0x98)) = a;
      c = 0;
      e = 0;
      if ((*((u32 *) (gw + 0x10))) != 0)
      {
        c = 0;
        if ((*((u32 *) (arg2 + 0xac))) != 0)
        {
          q = (u32 *) (arg2 + 0xb4);
          cnt2 = (u32 *) (arg2 + 0xb0);
          loop_goto_1:
          {
            *q += divInt32(*((u32 *) (gs + 0x320)), 0x1770);
            if (((--(*cnt2)) + 1) <= 0)
            {
              *cnt2 = 8;
cnt2 = 0;
              c = (*q) >> 16;
              *q &= 0xffff;
              d = 1 & (~((*((u16 *) (arg1 + 2))) >> 4));
              *((u32 *) (arg2 + 0x94)) = 0;
              *((u32 *) (arg2 + 0x98)) = 0;
              e = 0;
              goto loop_goto_end_1;
            }
          }

          if (1)
          {
            goto loop_goto_1;
          }
          loop_goto_end_1:
          ;

          ;
          ;
          ;
          ;
        }
      }
    }
  }
  if (gw[0x14ed] == 0xaa)
  {
    hf = 0;
    hit = hitTestEntities((struct Ent *) (*((u32 *) (arg2 + 0x12c))));
    if (hit != 0)
    {
      if ((*((s16 *) (((u8 *) hit) + 0x30))) > (*((s16 *) (arg1 + 0x16))))
      {
        hf = 1;
      }
      d = hf;
      hf = hit->f04;
      c = hf & 0xf;
      off = hf & 0xf0; b = off >> 4;
      acc += (u16) sub_0806D5C4(hit->f0e, *((u16 *) (gs + 0x2e8)));
      hf = (((u32) c) * 4) + (44 * (*((u32 *) (arg2 + 0x40)))); off = hf + (((u32) b) * 132);
      *((u32 *) (arg2 + 0x94)) = D_080DFC84[off];
      *((u32 *) (arg2 + 0x98)) = tbl[off + 1];
      e = tbl[off + 2];
    }
  }
  if ((*saved) == 3)
  {
    acc *= 4;
    if (e == 3)
    {
      e = 0;
      *saved = e;
      if ((*saved) == sentinel_const1)
      {
        acc *= 4;
        if (e == sentinel_const1)
        {
          e = 0;
          *saved = e;
        }
      }
    }
  }
  ret = (u16) (((((((((a + b) + c) + d) + e) + acc) + ((s32) a0)) + ((s32) arg1)) + ((s32) arg3)) + ((s32) gs)); goto done;
done:
    return ret;
}

