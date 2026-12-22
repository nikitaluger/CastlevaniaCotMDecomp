struct S_02025FF0_77CF4
{
  u8 _0[0x10];
  u32 f10;
  u8 _14[0x14ED - 0x14];
  u8 f14ED;
  u8 _14EE[0x173A - 0x14EE];
  u8 f173A;
  u8 _173B[0x18C2 - 0x173B];
  u16 f18C2;
};
extern struct S_02025FF0_77CF4 gMainWorkspace;

void sub_08077CF4(void *arg0)
{
  void *entity = arg0;
  void *body = *((void **) (((u8 *) entity) + 0x6C));
  u8 *vec = ((u8 *) body) + 4;
  u8 *stateObj = *((u8 **) (((u8 *) entity) + 0x38));
  s32 v;
  u16 flags;
  if (checkGlobalStateChange(entity, stateObj, vec) != 0)
    return;
  v = *((s32 *)(vec + 0x40)) + (s32)0xFFFFC000;
  *((s32 *)(vec + 0x40)) = v;
  if (v < 0)
    *((s32 *)(vec + 0x40)) = 0;
  setDirectionVector(vec, *(((u8 *)body) + 0x48));
  {
    s32 scale = *((s32 *)(vec + 0x40)) >> 8;
    s32 dx = *((s32 *)(vec + 8)) * scale;
    if (dx < 0)
      dx += 0xFF;
    *((s32 *)(((u8 *)body) + 4)) += dx >> 8;
  }
  {
    s32 scale = *((s32 *)(vec + 0x40)) >> 8;
    s32 dy = *((s32 *)(vec + 0xC)) * scale;
    if (dy < 0)
      dy += 0xFF;
    *((s32 *)(vec + 4)) += dy >> 8;
  }
  {
    u8 *part = *((u8 **) (vec + 0x2C));
    (void)&flags;
    flags = *((u16 *)(part + 0x14));
    if ((flags & 1) && !(flags & 2))
      spawnEffectAt(*((s32 *)(((u8 *)body) + 4)), *((s32 *)(vec + 4)), 0);
    *((u16 *)(part + 0x14)) = 0;
  }
  do { *((u16 *)stateObj) = gMainWorkspace.f18C2; } while (0);
  if (--(*((s32 *)(vec + 0x48))) == 0)
  {
    *((u8 *)(*((u8 **) (vec + 0x2C)) + 1)) = 0;
    ((u8 *)entity)[0x19 + (*((s16 *)((u8 *)entity + 0x22))) * 2] = 0;
    invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *(void **)0x08671BB0);
  }
  stepDelayTimer(vec + 0x1C, stateObj);
  sub_0806D588(stateObj, vec);
  if ((gMainWorkspace.f173A == 0x1C) || ((gMainWorkspace.f14ED == 0) && (gMainWorkspace.f10 != 0)))
  {
    sub_080C31E0(entity, *((void **) (((u8 *) entity) + 0x24)));
  }
  else
  {
    cullOffscreenEntity(entity, stateObj);
  }
}
