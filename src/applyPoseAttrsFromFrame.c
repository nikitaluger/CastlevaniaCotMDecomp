extern void copyPoseAttrs(void *, void *);
extern u8 gPoseAttrTableA[];
extern u8 gPoseAttrTableB[];

/* 4-byte entry of the frame pose-id table; only the second halfword is read. */
struct PoseIdEntry
{
  u8 pad[2];
  u16 poseId;
};

/* Applies the pose attribute records of the animation frame selected by
 * gfxInit to the two render parts (layerA, layerB) of a scripted multi-part
 * object, and stores the frame's priority byte on the second part. */
void applyPoseAttrsFromFrame(void *gfxInit, void *layerA, u8 *layerB)
{
  s32 poseIndex[2];
  s32 priority;
  s32 poseKey;
  s32 entryIndex;
  u8 *attrBPtr;
  s32 entryOffset;
  u32 *poseTablePtr;
  u32 poseTable;
  u16 poseId;
  struct PoseIdEntry *poseIdEntry;
  s16 frameOffset;
  poseIndex[0] = 0;
  poseIndex[1] = 0;
  priority = 0;
  poseTablePtr = *((u32 **) (((u8 *) gfxInit) + 8));
  frameOffset = *((s16 *) (((u8 *) gfxInit) + 0x0E));
  entryIndex = frameOffset + (*((u8 *) (((u8 *) gfxInit) + 1)));
  poseTable = *poseTablePtr;
  entryOffset = entryIndex * 4;
  poseIdEntry = (struct PoseIdEntry *) ((entryOffset + poseTable) - 4);
  poseId = poseIdEntry->poseId;
  poseKey = 0x0B;
  poseKey = ((s32) poseId) - poseKey;
  switch (poseKey)
  {
    case 0:
      poseIndex[0] = 1;
      break;

    case 1:
      poseIndex[0] = 2;
      poseIndex[1] = 0;
      if (0)
    {
    }
      priority = 5;
      break;

    case 5:
      poseIndex[0] = 2;
      poseIndex[1] = 1;
      priority = 5;
      break;

    case 9:
      poseIndex[0] = 2;
      break;

    case 13:

    case 14:
      poseIndex[0] = 3;
      break;

    case 17:
      poseIndex[1] = 2;
      priority = 5;
      break;

    case 19:
      if (1)
    {
      poseIndex[1] = 3;
    }
      priority = 5;
      break;

    case 22:
      poseIndex[0] = 4;
      poseIndex[1] = 4;
      priority = 5;
      break;

    case 25:
      poseIndex[1] = (poseIndex[0] = 5);
      priority = 5;
      break;

    case 28:

    case 31:
      poseIndex[0] = 6;
      poseIndex[1] = 6;
      priority = 5;
      break;

    case 34:
      poseIndex[0] = 7;
      break;

    case 37:
      poseIndex[0] = 8;
      break;

    case 40:
      poseIndex[0] = 9;
      break;

    case 42:
      poseIndex[0] = 10;
      break;

  }

  do
  {
    copyPoseAttrs(layerA, gPoseAttrTableA + (poseIndex[0] * 8));
  }
  while (0);
  copyPoseAttrs(layerB, attrBPtr = gPoseAttrTableB + (poseIndex[1] * 8));
  layerB[1] = priority;
}
