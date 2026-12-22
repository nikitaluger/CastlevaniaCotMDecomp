extern u8 gMainWorkspace[];
extern u8 gTilemapPages[];
extern u8 D_000018A8[];
extern u8 D_000018C2[];
extern u8 D_0000173A[];
extern u8 D_000014ED[];
extern s32 checkGlobalStateChange(void *, void *, void *);
extern void spawnEffectAt(s32, s32, s32);
extern s16 divInt32(s32, s16);
extern void stepDelayTimer(void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void cullOffscreenEntity(void *, void *);
extern void _call_via_r1(u32, u32);
extern s32 getTileTerrainB(u32, s32);
void sub_0807CEF8(void *arg0)
{
  u8 *r9;
  u8 *r8;
  u32 *new_var3;
  u8 *r6;
  long long new_var2;
  u8 *r7;
  u8 *r5;
  s32 r2;
  s32 r2_1;
  s32 *new_var;
  r9 = (u8 *) arg0;
  r8 = *((u8 **) (r9 + 0x6C));
  do { r6 = r8 + 4; } while (0);
  r7 = *((u8 **) (r9 + 0x38));
  if (checkGlobalStateChange(arg0, r7, r6) != 0)
  {
    return;
  }
  do { if ((*((s16 *) (r7 + 4))) > 0x100)
  {
    *((u16 *) (r7 + 4)) -= 0x80;
    *((u16 *) (r7 + 6)) -= 0x80;
    {
      s16 v;
      u32 c;
      v = *((s16 *) (r7 + 4));
      c = 0x80 << 3;
      r5 = *((u8 **) (r6 + 0x2C));
      *((u16 *) (r5 + 6)) = divInt32(c, v);
    }
    {
      s16 v;
      v = *((s16 *) (r7 + 6));
      r5 = *((u8 **) (r6 + 0x2C));
      *((u16 *) (r5 + 8)) = divInt32(0x80 << 3, v);
    }
  } } while (0);
  new_var = (s32 *) (r6 + 4);
  *((s32 *) (r6 + 0xC)) += 0x4000;
  if ((*((s32 *) (r6 + 0xC))) > 0x80000)
  {
    *((s32 *) (r6 + 0xC)) = 0x80000;
  }
  *((s32 *) (r8 + 4)) += *((s32 *) (r6 + 8));
  new_var3 = (s32 *) (r6 + 0xC);
  r2 = *new_var;
  r2 = r2 + (*new_var3);
  *new_var = r2;
  new_var2 = 0;
  if (*((u16 *) ((*((u8 **) (r6 + 0x2C))) + 0x14)))
  {
    do { spawnEffectAt(*((s32 *) (r8 + 4)), r2, 0); } while (0);
    _call_via_r1((u32) r9, *(new_var3 = (u32 *) (r9 + 0x24)));
    return;
  }
  r2_1 = ((u32) gMainWorkspace) + ((u32) D_000018A8);
  r2 = ((*((u8 *) r2_1)) << 6) + ((u32) gTilemapPages);
  if ((getTileTerrainB(r2, *((s32 *) (r8 + 4))) << 0x10) != 0)
  {
    do { spawnEffectAt(*((s32 *) (r8 + 4)), *new_var, 0); } while (0);
    _call_via_r1((u32) r9, *new_var3);
  }
  else
  {
    r2 = 0x000018C2;
    *((u16 *) (r7 + new_var2)) = *((u16 *) (((u32) gMainWorkspace) + r2));
    do { stepDelayTimer(r8 + 0x20, r7); } while (0);
    setSpriteScreenPosition(r7, r6);
    if (((*((u8 *) (((u32) gMainWorkspace) + ((u32) D_0000173A)))) == 0x1C) || (((*((u8 *) (((u32) gMainWorkspace) + (0x000014ED)))) == 0) && ((*((u32 *) (((u8 *) gMainWorkspace) + 0x10))) != 0)))
    {
      _call_via_r1((u32) r9, *new_var3);
      return;
    }
    cullOffscreenEntity(arg0, r7);
  }
}

