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

typedef struct
{
    u8 pad0[0x4];
    u16 m4;
    u16 m6;
} View_gCrossfadeGfxState;
void sub_0809E980(u8 *entity)
{
  View_gCrossfadeGfxState *__base_gCrossfadeGfxState_1;
  u8 *__base_gCrossfadeGfxState_2;
  u8 *gfx = *((u8 **) (entity + 0x38));
  u8 *body = *((u8 **) (entity + 0x3C));
  u8 *bodyData = body + 0x34;
  s32 b_1;
  s32 b_2;
  s32 v_1;
  s32 v_2;
  s32 v_3;
  s32 v_4;
  s32 moff = 0x18A8;
  *((s32 *) (body + 8)) = inline_fn(entity, 0x4C);
  *((s32 *) (body + 0xC)) = *((s32 *) (entity + 0x5C));
  *((s32 *) (body + 0x10)) = *((s32 *) (entity + 0x6C));
  do { setSpriteFlipForDirection(gfx); } while (0);
  if ((*((s8 *) (entity + 0x80))) != (*((s8 *) (entity + 0x7C))))
  {
    *((u8 *) (entity + 0x80)) = *((u8 *) (entity + 0x7C));
    {
      s32 h = 0x140;
      *((u16 *) (gfx + 4)) = h;
      *((u16 *) (gfx + 6)) = h - 0x40;
    }
    switch ((b_1 = *((s8 *) (entity + 0x7C))))
    {
      case 0:
        *((u8 *) (gfx + 0x2A)) &= 0xBF;
        break;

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
    __base_gCrossfadeGfxState_1 = (View_gCrossfadeGfxState *) gCrossfadeGfxState;
    __base_gCrossfadeGfxState_1->m4 = 0xFD << 6;
    __base_gCrossfadeGfxState_1->m6 = 0x808;
  }
  v_1 = *((u8 *) (gCameraState + moff));
  {
    s32 off = 0x1278 + ((v_1 + 1) * 64);
    v_1 = inline_fn(gCameraState, off);
  }
  /*__repair_chain_scope*/do { b_2 = v_1; b_2 += 0x8000; } while (0); /*__repair_chain_scope*/do { v_2 = b_2 & 0xFFFF0000; } while (0);
  __base_gCrossfadeGfxState_2 = (void *) (*((s32 *) (body + 8))); *((s32 *) (gfx + 0x14)) = (u32) __base_gCrossfadeGfxState_2 - v_2;
  v_3 = *((u8 *) (gCameraState + moff));
  {
    s32 off2 = 0x127C + ((v_3 + 1) * 64);
    v_3 = inline_fn(gCameraState, off2);
  }
  v_4 = (v_3 + 0xFFFF8000) & 0xFFFF0000;
  *((s32 *) (gfx + 0x18)) = (*((s32 *) (body + 0xC))) - v_4;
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
