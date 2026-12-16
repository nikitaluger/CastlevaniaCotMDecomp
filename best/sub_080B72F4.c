extern void *spawnBudgetedEffect(void *, s32);
extern void *gMainWorkspace;
void sub_080B72F4(void *arg0, s32 arg1)
{
  u8 *src;
  void *r2;
  u32 flag;
  void **nv;
  void **new_var;
  new_var = &gMainWorkspace;
  src = *((u8 **) (((u8 *) arg0) + 0x3C));
  nv = (void **) (((u8 *) (*new_var)) + 0x1870);
  r2 = spawnBudgetedEffect(*nv, 0xE3 * 2);
  if (!(r2 != 0))
  {
    return;
  }
  {
    unsigned long long tmp;
    s32 x;
    if (x)
    {
      *((u32 *) (((u8 *) r2) + 0x4C)) = *((u32 *) (src + 8));
      x = (tmp = *((u32 *) (src + 0xC)));
      *((u32 *) (((u8 *) r2) + 0x5C)) = x - (-0xFFEC0000);
    }
    else
    {
      *((u32 *) (((u8 *) r2) + 0x4C)) = *((u32 *) (src + 8));
      x = (tmp = *((u32 *) (src + 0xC)));
      *((u32 *) (((u8 *) r2) + 0x5C)) = x - (-0xFFEC0000);
    }
    if (1)
    {
      flag = (*((u16 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x38)))) + 2))) & ((char) 0x10);
      arg1 = -1;
      if (flag)
      {
        *(&arg1) = 1;
      }
      *((s8 *) (((u8 *) r2) + 0x6C)) = arg1;
    }
    *((s8 *) (((u8 *) r2) + 0x70)) = -1;
  }
}
