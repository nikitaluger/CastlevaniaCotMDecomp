struct S_02025FF0_7B01C
{
  u8 _0[0x10];
  u32 f10;
  u8 _14[0x14ED - 0x14];
  u8 f14ED;
  u8 _14EE[0x173A - 0x14EE];
  u8 f173A;
  u8 _173B[0x18A8 - 0x173B];
  u8 f18A8;
  u8 _18A9[0x18C2 - 0x18A9];
  u16 f18C2;
};
extern struct S_02025FF0_7B01C gMainWorkspace;
extern u8 gTilemapPages[];
extern u32 gScriptCallbackTable;
extern s32 checkGlobalStateChange(void *, void *, void *);
extern s32 getTileTerrainB(u32, s32, s32);
extern void startEffectTimer(void *, s32, void *);
extern void playSound(s32);
extern void invokeScriptStep(void *, void *, u32);
extern void sub_080C31E0(void *, void *);
extern void stepDelayTimer(void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void releaseEntityIfOffscreen(void *, void *);
static inline s32 sum2(s32 a, s32 b) { s32 r = a + b; return r; }
static inline u32 andOne(u16 f) { u32 m = 1; m &= f; return m; }

/** Updates a gravity-driven entity: applies vertical acceleration, checks for
 * ground/contact to trigger an impact effect, sound, and script step, then
 * updates screen position and despawns or exits on global state changes. */
void updateGravityEntity(void *arg0)
{
  void *self = arg0;
  void *stateBase = *((void **) (((u8 *) self) + 0x6C));
  u8 *state = ((u8 *) stateBase) + 4;
  u8 *sprite = *((u8 **) (((u8 *) self) + 0x38));
  u8 *motion = state;
  s32 velocityY;
  u32 flags;
  u8 tilePage;
  u32 tileAddr;
  s32 terrain;
  s16 scriptIndex;
  u32 zero;
  u32 *cbTable;
  s32 nextY;
  if (checkGlobalStateChange(self, sprite, motion) != 0) return;
  velocityY = (*((s32 *) (motion + 0xC))) + 0x2000;
  *((s32 *) (motion + 0xC)) = velocityY;
  if (velocityY > 0x80000)
  {
    *((s32 *) (motion + 0xC)) = 0x80000;
  }
  *((s32 *) (((u8 *) stateBase) + 4)) += *((s32 *) (motion + 8));
  nextY = (*((s32 *) (motion + 4))) + (*((s32 *) (motion + 0xC)));
  *((s32 *) (motion + 4)) = nextY;
  flags = andOne(*((u16 *) ((*((u8 **) (motion + 0x2C))) + 0x14)));
  if (flags) goto label_0808429A;
  tilePage = gMainWorkspace.f18A8;
  tileAddr = (u32)gTilemapPages + (tilePage << 6);
  terrain = getTileTerrainB(tileAddr, *((s32 *) (((u8 *) stateBase) + 4)), nextY);
  if ((terrain << 16) == 0) goto label_080842D2;
label_0808429A:
  startEffectTimer(((u8 *) stateBase) + 0x20, 0, (void *) 0x084FCB30);
  {
    u16 *p6 = (u16 *)(*((u8 **) (motion + 0x2C)) + 6);
    zero = 0;
    *p6 = 6;
  }
  *((u16 *) ((*((u8 **) (motion + 0x2C))) + 0x08)) = 6;
  playSound(0x88);
  scriptIndex = *((s16 *) (((u8 *) self) + 0x22));
  *((u8 *) (((u8 *) self) + scriptIndex * 2 + 0x19)) = zero;
  cbTable = &gScriptCallbackTable;
  invokeScriptStep(((u8 *) self) + 0x18, ((u8 *) self) + 0x22, *cbTable);
label_080842D2:
  *((u16 *) sprite) = gMainWorkspace.f18C2;
  stepDelayTimer(state + 0x1C, sprite);
  setSpriteScreenPosition(sprite, motion);
  if ((gMainWorkspace.f173A == 0x1C) || ((gMainWorkspace.f14ED == 0) && (gMainWorkspace.f10 != 0)))
  {
    sub_080C31E0(self, *((void **) (((u8 *) self) + 0x24)));
  }
  else
  {
    releaseEntityIfOffscreen(self, sprite);
  }
}
