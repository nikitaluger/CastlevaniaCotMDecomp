struct WS_18A8 { u8 _0[0x18A8]; u8 roomIdx; };
extern struct WS_18A8 gMainWorkspace;
struct CamEntry { s32 x; s32 y; u8 _pad[0x38]; };
struct CS_1278 { u8 _0[0x1278]; struct CamEntry cams[1]; };
extern struct CS_1278 gCameraState;

void sub_0805779C(void *obj)
{
  u8 *self;
  u8 *work;
  u8 *fx;
  u8 *obj28;
  s32 oldIndex;
  u32 *xs;
  u32 *ys;
  u16 *dirs;
  u32 temp;
  self = (u8 *) obj;
  fx = *((u8 **) (self + 0x38));

  work = *((u8 **) (self + 0x3C));
  do { oldIndex = work[0];
  work[0] = oldIndex + 1;
  if ((s8) work[0] == 4) {
    work[0] = 0;
  }

  xs = (u32 *) work + 1;
  obj28 = *((u8 **) (self + 0x28)); } while (0);
  temp = *((u32 *) (obj28 + 0x5C));
  do { xs[(s8) oldIndex] = temp; } while (0);
  ys = (u32 *) work + 5;
  dirs = (u16 *) work + 0x12;
  ys[(s8) oldIndex] = *((u32 *) (obj28 + 0x6C));
  dirs[(s8) oldIndex] = *((u32 *) (obj28 + 0x7C));

  if (*((u8 *) (*((u8 **) (self + 0x28)) + 0x8C)) != 0) {
    if (work[1] & 1) {
      *((u8 *) (fx + 0x2A)) |= 0x40;
    } else {
      *((u8 *) (fx + 0x2A)) &= 0xBF;
    }
    work[1] += 1;

    *((u32 *) (fx + 0x14)) = xs[(s8) work[0]] - ((gCameraState.cams[gMainWorkspace.roomIdx + 1].x + 0x8000) & 0xFFFF0000);
    *((u32 *) (fx + 0x18)) = ys[(s8) work[0]] - ((gCameraState.cams[gMainWorkspace.roomIdx + 1].y + 0xFFFF8000) & 0xFFFF0000);
    *((u16 *) (fx + 8)) = dirs[(s8) work[0]];
  } else {
    *((u8 *) (fx + 0x2A)) &= 0xBF;
  }

  *((u32 *) (((u8 *) obj) + 0x5C)) = xs[(s8) work[0]];
  *((u32 *) (self + 0x6C)) = ys[(s8) work[0]];
  *((u32 *) (self + 0x7C)) = dirs[(s8) work[0]];
}
