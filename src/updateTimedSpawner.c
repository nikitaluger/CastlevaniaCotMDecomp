extern void sub_08003740(void *, void *);
extern void startEffectTimer(void *, s32, s32);
extern void *spawnEntity(s32, s32, s32, s32);
extern void cullOffscreenEntity(void *, void *);
extern s32 checkGlobalStateChange(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
struct S_02025FF0 {
  u8 _0[0x10];
  u32 f10;
  u8 _1[0x14ED - 0x14];
  u8 f14ED;
  u8 _2[0x173A - 0x14EE];
  u8 f173A;
  u8 _3[0x18C2 - 0x173B];
  u16 f18C2;
};
extern struct S_02025FF0 gMainWorkspace;
extern u8 gSpawnTable[];
extern u8 gEffectData[];
extern s32 gScriptCallbackTable;
struct S_A0 {
  u8 _0[0x22];
  s16 f22;
  void *f24;
  void *f28;
  u8 _1[0x0C];
  void *f38;
  u8 _2[0x30];
  void *f6C;
};
struct S_6C { u8 _0[4]; s32 f4; };
struct S_7 {
  u8 _0[4];
  s32 f4;
  u8 _1[0x54 - 0x8];
  s32 f54;
};
struct S_38 { u16 f00; u16 f02; };
struct S_res {
  u8 _0[0x7C];
  s32 f7C;
  u8 _1[0x8C - 0x80];
  s32 f8C;
  u8 _2[0x9C - 0x90];
  s32 f9C;
};
struct Sub { u8 _0[0x19]; u8 f19; };
/**
 * Updates a timed spawner actor: decrements its countdown timer each frame, periodically spawns
 * entities at fixed positions, and when the timer reaches zero starts an effect timer and runs a
 * script callback. Positions the sprite on screen and either keeps the actor active or culls it when
 * offscreen.
 */
void updateTimedSpawner(struct S_A0 *actor)
{
  struct S_6C *listBase;
  struct S_7 *entry;
  struct S_7 *entryb;
  struct S_38 *state;
  struct S_res *spawned;
  s32 *outPtr;
  s32 newTimer;
  s32 timerVal;
  s32 lookupVal;
 do { listBase = actor->f6C; do { entry = (struct S_7 *) (((u8 *) listBase) + 4); state = actor->f38; entryb = entry; } while (0); if (checkGlobalStateChange(actor, state, entry) != 0) { goto end; } state->f00 = gMainWorkspace.f18C2; newTimer = entryb->f54 - 1; entryb->f54 = newTimer; if ((newTimer & 7) != 0) { goto skip; } spawned = spawnEntity((s32) actor->f28, 0x4C, 0xA, 0x12); if (spawned == ((void *) 0)) { goto skip; } spawned->f7C = listBase->f4; spawned->f8C = entryb->f4; outPtr = &spawned->f9C; lookupVal = gSpawnTable[(entryb->f54 >> 3) & 7]; *outPtr = (state->f02 & 0x10) ? ((lookupVal + 0x80) & 0xFF) : (lookupVal); skip: timerVal = entry->f54; } while (0);
  entry = (struct S_7 *) (((u8 *) entry) + 0x1C);
  if (timerVal == 0)
  {
    startEffectTimer(entry, 0, (s32) gEffectData);
    ((struct Sub *) (((u8 *) actor) + (actor->f22 * 2)))->f19 = (u8) timerVal;
    {
      s32 *fn = &gScriptCallbackTable;
      invokeScriptStep(((u8 *) actor) + 0x18, ((u8 *) actor) + 0x22, *fn);
    }
  }
  sub_08003740(entry, state);
  setSpriteScreenPosition(state, entryb);
  if ((gMainWorkspace.f173A == 0x1C) || ((gMainWorkspace.f14ED == 0) && (gMainWorkspace.f10 != 0)))
  {
    sub_080C31E0(actor, (s32) actor->f24);
  }
  else
  {
    cullOffscreenEntity(actor, state);
  }
  end:
  return;

}
