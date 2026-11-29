extern s32 isGameStatusFlagSet(s32);
extern u8 D_02020BD8[];
extern u8 D_02027858[];
extern u8 D_02027870[];
extern u8 D_02027850[];
extern void *gMainObjTimerCallbacks[];
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern void sub_0805FB5D(void);
typedef void (*TimerCallback)(s32, s32, s32, s32, s32, s32);
inline static int inline_fn(s16 arg0, s32 *arg1)
{
  return arg0 < arg1[2];
}

void sub_0805F590(u8 *obj)
{
  u8 *state = *((u8 **) (obj + 0x3c));
  s32 count = 0;
  u8 *item = *((u8 **) state);
  u8 *buf = D_02020BD8;
  s32 bounds[6];
  u32 i;
  u8 *temp;
  do
  {
    do
    {
      if (!((*((u16 *) (item + 0xa))) & 0x8000))
      {
        do
        {
          u16 flags = *((u16 *) (item + 0xa));
          u16 id = *((u16 *) (item + 8));
          if (id == 0)
          {
            *((u8 **) (buf + 4)) = item;
            buf += 8;
            count++;
          }
          else
            if (!(flags & 0x200))
          {
            if (isGameStatusFlagSet(id) != 0)
            {
              *((u8 **) (buf + 4)) = item;
              buf += 8;
              count++;
            }
          }
          else
            if (isGameStatusFlagSet(id) == 0)
          {
            *((u16 *) buf) = 8;
            *((u8 **) (buf + 4)) = item;
            buf += 8;
            count++;
          }
          item += 0xc;
        }
        while (!((*((u16 *) (item + 0xa))) & 0x8000));
      }
      *((u16 *) (state + 4)) = count;
    }
    while (0);
  }
  while (0);
  {
    u32 k = (*((u8 *) (gMainWorkspace + 0x18a8))) + 1;
    u32 off = k << 6;
    s32 vy = *((s32 *) ((gCameraState + 0x1278) + off));
    s32 vx;
    s32 y;
    s32 x;
    do
    {
      if (vy < 0)
      {
        vy += 0xffff;
      }
      y = vy >> 16;
      vx = *((s32 *) ((temp = gCameraState + 0x127c) + off));
      if (vx < 0)
      {
        vx += 0xffff;
      }
      x = vx >> 16;
    }
    while (0);
    bounds[0] = y - 0x40;
    bounds[1] = y + 0x130;
    bounds[2] = x - 0x40;
    bounds[3] = x + 0x120;
    bounds[4] = (s32) (obj + 0x18);
    bounds[5] = (s32) (obj + 0x22);
  }
  for (i = 0; i < ((u16) (*((u16 *) (state + 4)))); i++)
  {
    u16 flags;
    item = *((u8 **) ((D_02020BD8 + 4) + (i * 8)));
    flags = *((u16 *) (item + 0xa));
    if (!(flags & 0x100))
    {
      s16 ax = *((s16 *) item);
      s16 ay = *((s16 *) (item + 2));
      if ((((ax < bounds[0]) || (ax > bounds[1])) || inline_fn(ay, bounds)) || (ay > bounds[3]))
      {
        continue;
      }
    }
    {
      u16 kind = *((u16 *) (item + 4));
      if (((u16) (kind - 0x1ea)) > 0x16)
      {
        void *cb_a2;
        cb_a2 = sub_0805FB5D;
        ((TimerCallback) cb_a2)(bounds[0], bounds[1], bounds[2], bounds[3], bounds[4], bounds[5]);
      }
      else
      {
        void *cb_a1;
        cb_a1 = *((void **) D_02027858);
        ((TimerCallback) cb_a1)(bounds[0], bounds[1], bounds[2], bounds[3], bounds[4], bounds[5]);
      }
    }
  }

}

