struct S_02025FF0_78C6C
{
  u8 _0[0x10];
  u32 f10;
  u8 _14[0x14ED - 0x14];
  u8 f14ED;
  u8 _14EE[0x173A - 0x14EE];
  u8 f173A;
  u8 _173B[0x18A8 - 0x173B];
  u8 f18A8; /* current tilemap page, indexes gTilemapPages in 0x40-byte pages */
  u8 _18A9[0x18C2 - 0x18A9];
  u16 f18C2; /* value copied into the first sprite word each frame */
};
extern struct S_02025FF0_78C6C gMainWorkspace;
extern u8 gTilemapPages[];
extern s32 checkGlobalStateChange(void *, void *, void *);
extern s32 getTileTerrainB(void *, s32, s32);
extern void spawnEffectAt(s32, s32, s32);
extern void *spawnEntity(s32, s32, s32, s32);
extern void stepDelayTimer(void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void sub_080C31E0(void *, void *);
extern void releaseEntityIfOffscreen(void *, void *);

/*
 * Per-frame update of a gravity-driven projectile: accelerates downward (capped
 * at 0x80000), integrates x/y, and on terrain contact spawns an impact effect
 * and destroys itself. It drops a trail entity every 4 frames, updates its
 * sprite, and is released when it leaves the screen or when the current game
 * state (workspace flags 0x173A/0x14ED/0x10) says it should go.
 */
void updateFallingProjectile(void *arg0)
{
  u8 *entity = (u8 *)arg0;
  void *body = *((void **) (entity + 0x6C));
  u8 *bodyPos = ((u8 *) body) + 4;
  u8 *stateObj = *((u8 **) (entity + 0x38));
  u8 *vec = bodyPos;
  s32 newY;
  void *spawned;
  void *mapBase;
  if (checkGlobalStateChange(entity, stateObj, vec) == 0)
  {
    {
      s32 vy = *((s32 *) (vec + 0xC));
      vy += 0x4000;
      *((s32 *) (vec + 0xC)) = vy;
      if (vy > 0x80000)
      {
        *((s32 *) (vec + 0xC)) = 0x80000;
      }
    }
    *((s32 *) (((u8 *) body) + 4)) += *((s32 *) (vec + 8));
    newY = (*((s32 *) (vec + 4))) + (*((s32 *) (vec + 0xC)));
    *((s32 *) (vec + 4)) = newY;
    mapBase = gTilemapPages + (gMainWorkspace.f18A8 << 6);
    if ((u16)getTileTerrainB(mapBase, *((s32 *) (((u8 *) body) + 4)), newY) != 0)
    {
      spawnEffectAt(*((s32 *) (((u8 *) body) + 4)), *((s32 *) (vec + 4)), 0);
      goto block_9;
    }
    if (--(*((s32 *) (vec + 0x54))) == 0)
    {
      spawned = spawnEntity(*((s32 *) (entity + 0x28)), 0x48, 0x0A, 0x12);
      if (spawned != 0)
      {
        *((s32 *) (((u8 *) spawned) + 0x7C)) = *((s32 *) (((u8 *) body) + 4));
        *((s32 *) (((u8 *) spawned) + 0x8C)) = *((s32 *) (vec + 4));
      }
      *((s32 *) (vec + 0x54)) = 4;
    }
    *((u16 *) stateObj) = gMainWorkspace.f18C2;
    stepDelayTimer(bodyPos + 0x1C, stateObj);
    setSpriteScreenPosition(stateObj, vec);
    if ((gMainWorkspace.f173A == 0x1C) || ((gMainWorkspace.f14ED == 0) && (gMainWorkspace.f10 != 0)))
    {
      block_9:
      sub_080C31E0(entity, *((void **) (entity + 0x24)));
    }
    else
    {
      releaseEntityIfOffscreen(entity, stateObj);
    }
  }
}
