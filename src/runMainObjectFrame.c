extern void createChildObject(void *, int);
extern void updateObjectTree(s32);
extern void sub_08006234(void);
extern void initCrossfadeGfxState(void);
extern u8 getSceneSpawnCategory(void);
extern void invokeScriptStep(void *, void *, u32);
extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
/* Sound-command slots in IWRAM. */
struct SoundCmd { u8 _pad[4]; u16 id; u16 mode; u16 counter; };
extern struct SoundCmd gCrossfadeGfxState;
static inline u32 decrementCounter(s32 dummy, struct SoundCmd *p) {
  u32 v = p->counter;
  v -= 2;
  p->counter = v;
  return v;
}
/*
 * Advances the main object: updates the global object trees, handles a pending
 * scene/sound state change, then dispatches the object's step script.
 */
/* One frame of the main object: walk the three object trees and bump the frame counter, advance the crossfade sound command and pending scene/reload state, spawn an input-selected child once, then dispatch the object's current step through the main-object timer callback table. */ void runMainObjectFrame(void *obj)
{
  u8 *mainObj;
  u8 *gameState;
  u8 *workspace;
  u32 fadeCountdown;
  u32 fadeState;
  u32 fadeStateAddr;
  s32 *frameCounter;
  u8 *reloadFlag;
  u8 inputCode;
  u8 *spawnFlag;
  s16 stepIndex;
  u8 *stepByte;
  u32 *timerCallbackSlot;
  mainObj = (u8 *) obj;
  gameState = gGameStatus;
  workspace = gMainWorkspace;
  updateObjectTree(*((s32 *) (workspace + 0x1854)));
  updateObjectTree(*((s32 *) (workspace + 0x1860)));
  frameCounter = (s32 *) (workspace + 0x1894);
  *frameCounter += 1;
  updateObjectTree(*((s32 *) (workspace + 0x1888)));
  if ((*((u32 *) (workspace + 0x14C0)) & 0x40000000) == 0)
  {
    fadeCountdown = decrementCounter(0, &gCrossfadeGfxState);
    fadeCountdown = fadeCountdown << 16;
    if (fadeCountdown != 0) goto L6F04;
  }
  fadeState = *((u32 *) (workspace + 0x14C0));
  if (fadeState == 0)
  {
    gCrossfadeGfxState.id = *((u16 *) (workspace + 0x176A));
    gCrossfadeGfxState.mode = *((u16 *) (workspace + 0x176C));
    gCrossfadeGfxState.counter = *((u16 *) (workspace + 0x176E));
  }
  else
  {
    u16 *sceneId = (u16 *) (gameState + 0x94);
    if ((*sceneId) == 0x0200) initCrossfadeGfxState();
  }
  L6EAE:
  {
    u32 wsBase = (u32) gMainWorkspace;
    fadeStateAddr = wsBase + 0x14C0;
    *((u32 *) fadeStateAddr) = 0;
    reloadFlag = (u8 *) (wsBase + 0x18C4);
  }
  if ((*reloadFlag) == 0xFF)
  {
    sub_08006234();
    *reloadFlag = 0;
  }
  inputCode = getSceneSpawnCategory();
  spawnFlag = gameState + 0x9B;
  spawnFlag = spawnFlag + inputCode;
  if ((*spawnFlag) == 0)
  {
    *spawnFlag = 1;
    createChildObject(mainObj, 0x13);
  }
  stepIndex = *((s16 *) (mainObj + 0x22));
  stepByte = (u8 *)((stepIndex * 2) + (u32)mainObj) + 0x19;
  *stepByte = 0;
  timerCallbackSlot = (u32 *) 0x08671BB0;
  invokeScriptStep(mainObj + 0x18, mainObj + 0x22, *timerCallbackSlot);
  L6F04:
  return;
}
