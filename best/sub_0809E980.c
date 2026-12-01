extern void setSpriteFlipForDirection(void *);
extern void setObjectAnimationFrame(void *, void *, s32, s32);
extern volatile unsigned short updateObjectDisplayState(void *, void *);
extern void stepAnimationTrack(void *, void *);
extern void initCrossfadeGfxState(void);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 gCrossfadeGfxState[];
inline static s32 inline_fn(u8 *arg0, s32 arg1)
{
  return *((s32 *) (arg0 + arg1));
}

void sub_0809E980(u8 *entity)
{
  u8 *__base_gCrossfadeGfxState;
  u8 *gfx = *((u8 **) (entity + 0x38));
  u8 *body = *((u8 **) (entity + 0x3C));
  u8 *bodyData = body + 0x34;
  s32 b;
  s32 v;
  s32 moff = 0x18A8;
  *((s32 *) (body + 8)) = inline_fn(entity, 0x4C);
  *((s32 *) (body + 0xC)) = *((s32 *) (entity + 0x5C));
  *((s32 *) (body + 0x10)) = *((s32 *) (entity + 0x6C));
  setSpriteFlipForDirection(gfx);
  if ((*((s8 *) (entity + 0x80))) != (*((s8 *) (entity + 0x7C))))
  {
    *((u8 *) (entity + 0x80)) = *((u8 *) (entity + 0x7C));
    {
      s32 h = 0x140;
      *((u16 *) (gfx + 4)) = h;
      *((u16 *) (gfx + 6)) = h - 0x40;
    }
    b = *((s8 *) (entity + 0x7C));
    switch (b)
    {
      case 0:
        *((u8 *) (gfx + 0x2A)) &= 0xBF;
        do
      {
        break;
      }
      while (0);

      case 1:
        *((u8 *) (gfx + 0x2A)) |= 0x40;
        setObjectAnimationFrame(gfx, bodyData, 2, 1);
        break;

      case 2:
        *((u8 *) (gfx + 0x2A)) |= 0x40;
        *((u8 *) (entity + 0x84)) = 0;
        break;

    }

  }
  if ((*((s8 *) (entity + 0x7C))) != 0)
  {
    __base_gCrossfadeGfxState = gCrossfadeGfxState;
    *((u16 *) (__base_gCrossfadeGfxState + 4)) = 0xFD << 6;
    *((u16 *) (__base_gCrossfadeGfxState + 6)) = 0x808;
  }
  v = *((u8 *) (gMainWorkspace + moff));
  {
    s32 off = 0x1278 + ((v + 1) * 64);
    v = inline_fn(gCameraState, off);
  }
  b = v; b += 0x8000; v = b & 0xFFFF0000;
  __base_gCrossfadeGfxState = (void *) (*((s32 *) (body + 8))); *((s32 *) (gfx + 0x14)) = (u32) __base_gCrossfadeGfxState - v;
  v = *((u8 *) (gMainWorkspace + moff));
  {
    s32 off2 = 0x127C + ((v + 1) * 64);
    v = inline_fn(gCameraState, off2);
  }
  v = (v + 0xFFFF8000) & 0xFFFF0000;
  *((s32 *) (gfx + 0x18)) = (*((s32 *) (body + 0xC))) - v;
  if (updateObjectDisplayState(gfx, body) == 0)
  {
    if (1)
    {
    }
    if ((*((s8 *) (entity + 0x7C))) != 0)
    {
      stepAnimationTrack(gfx, bodyData);
    }
    if ((*((s8 *) (entity + 0x7C))) == 2)
    {
      if ((*((u8 *) (entity + 0x84))) <= 7)
      {
        *((u16 *) (gfx + 4)) -= 0x14;
        *((u16 *) (gfx + 6)) += 0x40;
      }
      else
      {
        *((u16 *) (gfx + 4)) += 0x40;
        *((u16 *) (gfx + 6)) += 0x40;
        *((u8 *) (entity + 0x7C)) = (*((u8 *) (entity + 0x7C))) + 1;
        if (((u8) ((*((u8 *) (entity + 0x7C))) + 1)) == 0x12)
        {
          initCrossfadeGfxState();
          *((u8 *) (entity + 0x7C)) = 0;
        }
      }
    }
  }
}

