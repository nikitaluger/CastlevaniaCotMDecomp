extern void uploadPendingSpriteGraphic(void *, void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
/**
 * Per-frame update of a spawned angle effect. It toggles the sprite's horizontal flip, uploads a
 * pending graphic, copies the effect's world position into the work state, and converts that position
 * to room-local screen coordinates using the camera scroll offsets.
 */
void updateAngleEffectSprite(void *entity)
{
  void *sprite;
  void *workState;
  s32 flipX;
  u32 flipRange;
  unsigned short frameDelta;
  u8 *cameraState;
  u8 *workspaceCounter;
  u32 scrollRowOffset;
  u8 *scrollXPtr;
  u8 *scrollYPtr;
  sprite = *((void **) (((u8 *) entity) + 0x38));
  workState = *((void **) (((u8 *) entity) + 0x3C));
  flipX = 0x10;
  if ((*((u8 *) (((u8 *) entity) + 0x9C))) != 0)
  {
    if (((*((u16 *) (((u8 *) entity) + 0x22))) & 2) == 0)
    {
      *((u16 *) sprite) = ((*((u16 *) sprite)) & 0x0FFF) | 0x6000;
    }
    else
    {
      *((u16 *) sprite) &= 0x0FFF;
    }
    *((u8 *) ((*((u8 **) (((u8 *) workState) + 0x28))) + 1)) = 0;
  }
  else
  {
    *((u16 *) sprite) &= 0x0FFF;
  }
  uploadPendingSpriteGraphic(*((void **) (((u8 *) entity) + 0x28)), *((void **) (((u8 *) workState) + 0x28)));
  *((u32 *) (((u8 *) workState) + 8)) = *((u32 *) (((u8 *) entity) + 0x5C));
  *((u32 *) (((u8 *) workState) + 0xC)) = *((u32 *) (((u8 *) entity) + 0x6C));
  frameDelta = (*((u16 *) (((u8 *) entity) + 0x8C))) - 0x4001;
  flipRange = frameDelta << 16;
  if (flipRange <= 0x7FFE0000)
  {
    *((u16 *) (((u8 *) sprite) + 2)) &= 0xFFEF;
  }
  else
  {
    *((u16 *) (((u8 *) sprite) + 2)) = flipX | (*((u16 *) (((u8 *) sprite) + 2)));
  }
  cameraState = gCameraState;
  workspaceCounter = gMainWorkspace;
  workspaceCounter += 0x18A8;
  scrollRowOffset = (((u32) (*workspaceCounter)) + 1) * 0x40;
  scrollXPtr = cameraState + 0x1278;
  *((u32 *) (((u8 *) sprite) + 0x14)) = (*((u32 *) (((u8 *) workState) + 8))) - (((*((s32 *) (scrollRowOffset + ((u32) scrollXPtr)))) + 0x8000) & 0xFFFF0000);
  scrollRowOffset = (((u32) (*workspaceCounter)) + 1) * 0x40;
  scrollYPtr = cameraState + 0x127C;
  *((u32 *) (((u8 *) sprite) + 0x18)) = (*((u32 *) (((u8 *) workState) + 0xC))) - (((*((s32 *) (scrollRowOffset + ((u32) scrollYPtr)))) + 0xFFFF8000) & 0xFFFF0000);
}

