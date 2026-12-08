extern void uploadPendingSpriteGraphic(void *, void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
void sub_080A8D24(void *entity)
{
  void *gfx;
  void *motion;
  s32 flipBit;
  u32 check;
  unsigned short sum;
  u8 *roomData;
  u8 *roomIdx;
  u32 roomOffset;
  u8 *scrollX;
  u8 *scrollY;
  gfx = *((void **) (((u8 *) entity) + 0x38));
  motion = *((void **) (((u8 *) entity) + 0x3C));
  flipBit = 0x10;
  if ((*((u8 *) (((u8 *) entity) + 0x9C))) != 0)
  {
    if (((*((u16 *) (((u8 *) entity) + 0x22))) & 2) == 0)
    {
      *((u16 *) gfx) = ((*((u16 *) gfx)) & 0x0FFF) | 0x6000;
    }
    else
    {
      *((u16 *) gfx) &= 0x0FFF;
    }
    *((u8 *) ((*((u8 **) (((u8 *) motion) + 0x28))) + 1)) = 0;
  }
  else
  {
    *((u16 *) gfx) &= 0x0FFF;
  }
  uploadPendingSpriteGraphic(*((void **) (((u8 *) entity) + 0x28)), *((void **) (((u8 *) motion) + 0x28)));
  *((u32 *) (((u8 *) motion) + 8)) = *((u32 *) (((u8 *) entity) + 0x5C));
  *((u32 *) (((u8 *) motion) + 0xC)) = *((u32 *) (((u8 *) entity) + 0x6C));
  sum = (*((u16 *) (((u8 *) entity) + 0x8C))) - 0x4001;
  check = sum << 16;
  if (check <= 0x7FFE0000)
  {
    *((u16 *) (((u8 *) gfx) + 2)) &= 0xFFEF;
  }
  else
  {
    *((u16 *) (((u8 *) gfx) + 2)) = flipBit | (*((u16 *) (((u8 *) gfx) + 2)));
  }
  roomData = gCameraState;
  roomIdx = gMainWorkspace;
  roomIdx += 0x18A8;
  roomOffset = (((u32) (*roomIdx)) + 1) * 0x40;
  scrollX = roomData + 0x1278;
  *((u32 *) (((u8 *) gfx) + 0x14)) = (*((u32 *) (((u8 *) motion) + 8))) - (((*((s32 *) (roomOffset + ((u32) scrollX)))) + 0x8000) & 0xFFFF0000);
  roomOffset = (((u32) (*roomIdx)) + 1) * 0x40;
  scrollY = roomData + 0x127C;
  *((u32 *) (((u8 *) gfx) + 0x18)) = (*((u32 *) (((u8 *) motion) + 0xC))) - (((*((s32 *) (roomOffset + ((u32) scrollY)))) + 0xFFFF8000) & 0xFFFF0000);
}

