void sub_080A84AC(void *arg0, void *arg1, void *arg2, void *arg3)
{
  u32 idx3;
  short new_var2;
  s32 poseIndex;
  u16 val;
  void *new_var5;
  u8 *new_var3;
  u8 *a2;
  u8 *a3;
  u32 **new_var;
  u32 *dirTable;
  int new_var6;
  s32 dirIndex;
  u8 *dirEntryAddr;
  int new_var4;
  a2 = (u8 *) arg2;
  a3 = (u8 *) arg3;
  new_var2 = 0x1000;
  poseIndex = 0;
  idx3 = ((u32) (((idx3 = *((u16 *) (((u8 *) arg0) + 8))) + new_var2) & 0xFFFF)) >> 13;
  new_var = *((u32 ***) (((u8 *) arg1) + 8));
  dirIndex = (*((s16 *) (((u8 *) arg1) + 0x0E))) + (*((u8 *) (((u8 *) arg1) + 1)));
  dirTable = *new_var;
  dirEntryAddr = ((((u32) dirIndex) * 4) + ((u32) dirTable)) - 4;
  val = *((u16 *) (dirEntryAddr + 2));
  switch (*((u16 *) (dirEntryAddr + 2)))
  {
    case 0:
      poseIndex = 0;
      break;

    case 3:
      poseIndex = 1;
      break;

    case 6:
      poseIndex = 2;
      break;

    case 13:
      poseIndex = 3;
      break;

    case 16:
      if (new_var)
    {
      *(&poseIndex) = 4;
      break;
    }
    else
    {
      *(&poseIndex) = 4;
      break;
    }

    case 18:
      poseIndex = 5;
      break;

    default:
      break;

  }

  new_var5 = *((void **) (a2 + 0x28));
  new_var6 = ((u32) poseIndex) * 128;
  new_var4 = idx3 * 16;
  new_var3 = (((u8 *) 0x08101D1C) - (-new_var4)) + new_var6;
  copyPoseAttrs(new_var5, (((u8 *) 0x08101D1C) - (-(idx3 * 16))) + new_var6);
  copyPoseAttrs(*((void **) (a3 + 0x114)), ((((u8 *) 0x08101D1C) - (-(idx3 * 16))) + (((u32) poseIndex) * 128)) + 8);
}
