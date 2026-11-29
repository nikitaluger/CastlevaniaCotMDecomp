s32 getSpawnBehaviorIndex(void)
{
  if ((*((s16 *) 0x020279E8)) == 0x06)
  {
    return 0;
  }
  return -1;
}
