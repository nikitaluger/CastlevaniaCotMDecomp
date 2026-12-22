extern s32 isGameStatusFlagSet(s32);
extern u8 gSpawnRecs[];
extern u8 D_02027850[];
extern u8 D_02027858[];
extern u8 D_02027870[];
extern void *gScriptCallbackTable[];
extern void *gActiveObjectPoolHead[];
extern void *sub_0805FB88(void);
extern void *sub_0805FB5C(void);
extern void *sub_0805FA88(s32, s32);
extern void *sub_08007624(void *, s32);
extern void invokeScriptStep(s32, s32, s32);
struct EntityState
{
  u8 *item;
  u16 count;
  u8 _pad[0x38];
};
struct Entity
{
  u8 _0[0x18];
  u8 f19;
  u8 f18;
  u8 _1a[8];
  u16 f22;
  u8 _24[0x18];
  struct EntityState *state;
};
struct GlobalA
{
  u8 _0[0x18a8];
  u8 cameraIndex;
  u8 _pad[0x157];
};
struct GlobalB
{
  u8 _0[0x1278];
  u32 x;
  u32 y;
};
extern struct GlobalA gMainWorkspace;
extern struct GlobalB gCameraState;
inline static u8 *inline_fn(u8 *arg0, u32 arg1)
{
  return (arg0 + 0x1278) + arg1;
}

void sub_0805F590(struct Entity *obj)
{
  struct EntityState *state = obj->state;
  s32 count = 0;
  u8 *buf = gSpawnRecs;
  u8 *item = state->item;
  s32 bounds[6];
  u32 i;
  u8 *entBuf;
  void *cb;
  void *defCb;
  void *ent;
  s16 n;
  while (!((*((u16 *) (item + 0xa))) & 0x8000))
  {
    u16 flags = *((u16 *) (item + 0xa));
    u16 id = *((u16 *) (item + 8));
    if (id == 0)
    {
      goto doAdd;
    }
    if (flags & 0x200)
    {
      if (isGameStatusFlagSet(id) == 0)
      {
        goto nextItem;
      }
    }
    else
      if (isGameStatusFlagSet(id) != 0)
    {
      goto nextItem;
    }
    doAdd:
    *((u16 *) buf) = 8;

    *((u8 **) (buf + 4)) = item;
    buf += 8;
    count++;
    nextItem:
    item += 0xc;

  }

  state->count = count;
  {
    u8 *cam = (u8 *) (&gCameraState);
    u32 k = gMainWorkspace.cameraIndex + 1;
    u32 off = k << 6;
    s32 vy = *((s32 *) inline_fn(cam, off));
    s32 y;
    s32 vx;
    s32 x;
    do
    {
      if (vy < 0)
      {
        vy += 0xffff;
      }
      y = vy >> 16;
      vx = *((s32 *) ((((u8 *) (&gCameraState)) + 0x127c) + off));
      if (vx < 0)
      {
        vx += 0xffff;
      }
      x = vx >> 16;
      bounds[0] = y - 0x40;
      bounds[1] = y + 0x130;
      bounds[2] = x - 0x40;
      bounds[4] = (s32) (((u8 *) obj) + 0x18);
    }
    while (0);
    bounds[3] = x + 0x120;
    bounds[5] = (s32) (((u8 *) obj) + 0x22);
  }
  defCb = sub_0805FB88;
  n = *((s16 *) (((u8 *) state) + 4));
  for (i = 0; i < ((u32) n); i++)
  {
    u16 kind;
    entBuf = (void *) gSpawnRecs;
    do
    {
      entBuf = (void *) (((char *) entBuf) + ((s32) (i * 8)));
    }
    while (0);
    item = *((u8 **) ((gSpawnRecs + 4) + (i * 8)));
    if (!((*((u16 *) (item + 0xa))) & 0x100))
    {
      s16 *coords = (s16 *) item;
      s16 ax = coords[0];
      s16 ay = coords[1];
      if ((((ax < bounds[0]) || (ax > bounds[1])) || (ay < bounds[2])) || (ay > bounds[3]))
      {
        continue;
      }
    }
    kind = *((u16 *) (item + 4));
    if (((u16) (kind - 0x1ea)) <= 0x16)
    {
      cb = *((void **) D_02027858);
    }
    else
      if (((u16) (kind - 0x86)) > 0x15b)
    {
      if (((u16) (kind - 0x1e2)) <= 7)
      {
        cb = *((void **) D_02027870);
      }
      else
        if (kind == 0x80)
      {
        cb = *((void **) D_02027850);
      }
      else
      {
        continue;
      }
    }
    else
    {
      ent = *((void **) gActiveObjectPoolHead); cb = (void *) ent;
      if (((u16) (kind - 0x10074)) > 0x69)
      {
        ent = sub_08007624(cb, kind);
        if (ent != 0)
        {
          *((u8 **) (ent + 0xac)) = entBuf;
          *((void **) (ent + 0x24)) = sub_0805FB5C;
          {
            s32 andMask = ~1;
            andMask &= *((u16 *) entBuf);
            *((u16 *) entBuf) = andMask;
          }
        }
        continue;
      }
    }
    ent = sub_0805FA88((s32)cb, kind);
    do
    {
      do
      {
        if (ent != 0)
        {
          *((u8 **) (ent + 0xac)) = entBuf;
          *((void **) (ent + 0x24)) = sub_0805FB88;
          ent = 0;
          *((u16 *) entBuf) &= ~1;
        }
      }
      while (0);
    }
    while (0);
  }

  *((u8 *) ((((u8 *) obj) + ((*((s16 *) (((u8 *) obj) + 0x22))) * 2)) + 0x19)) = 0;
  invokeScriptStep(bounds[4], bounds[5], *((s32 *) gScriptCallbackTable));
}

