void allocWorkSlot(void *, s32, s32, s32);
void setAnimationFrame(s32, s32, s32, s32);
s16 getSpriteFacingSign(s32);
s32 sub_08016830(s32);
void *spawnBudgetedEffect(s32, s32);
s32 sub_080C31E0(void *, s32);
void invokeScriptStep(void *, void *, s32);
extern u8 gMainWorkspace[];
extern u8 gScriptCallbackTable[];

/* Timing block of the effect at state + 0x48. */
typedef struct EffectTimers {
    u8 pad0[0xE];
    u16 animTimer;    /* +0x0E: frames left in the current animation step */
    u16 lifeTimer;    /* +0x10: total remaining life */
    u8 pad12[2];
    void *flagTarget; /* +0x14: object whose +0x5C flag is set when the effect ends */
} EffectTimers;

/* Animation/timer state kept at entity + 0x3C. */
typedef struct EffectState {
    u8 pad0[8];
    s32 x;               /* +0x08: 16.16 world x */
    s32 y;               /* +0x0C: 16.16 world y */
    u8 pad10[0x24];
    u8 anim[0x14];       /* +0x34: animation descriptor */
    EffectTimers timers; /* +0x48 */
} EffectState;

/*
 * Per-frame update of an effect emitter: plays frame 0xB of its animation and
 * ticks its animation timer; when that expires it either ends the effect (sets
 * the owner's end flag and advances the script) or, while the effect is still
 * alive and fewer than 6 kind-0x102 objects exist, spawns another kind-0x102
 * effect at the emitter position with the emitter's facing.
 */
void updateEffectEmitter(void *arg0)
{
  void *sprite;
  EffectState *state;
  void *anim;
  EffectTimers *timers;
  s32 animTime;
  s32 lifeTime;
  void *flagTarget;
  void *effect;
  s32 *handler;
  void *workArea;
  s32 yPos;
  s32 xPos;
  s32 zero;
  s32 zero2;
  s32 *handlerTable;
  u8 *workspace;
  u32 workspaceOffset;
  s32 spawnX;
  s32 spawnY;
  if (arg0 || workspaceOffset)
  {
    sprite = *((void **) (((u8 *) arg0) + 0x38));
    state = (EffectState *) *((void **) (((u8 *) arg0) + 0x3C));
    anim = state->anim;
    timers = &state->timers;
    setAnimationFrame((s32) sprite, (s32) anim, 0xB, 0);
    animTime = ((u16) timers->animTimer) - 1;
    zero = 0;
    timers->animTimer = animTime;
  }
  else
  {
    sprite = *((void **) (((u8 *) arg0) + 0x38));
    state = (EffectState *) *((void **) (((u8 *) arg0) + 0x3C));
    anim = state->anim;
    timers = &state->timers;
    setAnimationFrame((s32) sprite, (s32) anim, 0xB, 0);
    animTime = ((u16) timers->animTimer) - 1;
    zero = 0;
    timers->animTimer = animTime;
  }
  if (((s32) (animTime << 16)) > 0)
  {
    return;
  }
  lifeTime = ((u16) timers->lifeTimer) - 1;
  timers->lifeTimer = lifeTime;
  if ((((s32) (lifeTime << 16)) < 0) || ((timers->animTimer = 0x46, sub_08016830(0x102) > 6)))
  {
    timers->animTimer = 0x14;
    flagTarget = timers->flagTarget;
    if (flagTarget != ((void *) 0))
    {
      *((u16 *) (((u8 *) flagTarget) + 0x5C)) |= 2;
    }
    *((s8 *) ((((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2)) + 0x19)) = zero;
    handlerTable = (s32 *) gScriptCallbackTable;
    handler = &(*handlerTable);
    invokeScriptStep(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, *handler);
    return;
  }
  workspace = gMainWorkspace;
  workspaceOffset = 0x1870;
  effect = spawnBudgetedEffect(*((s32 *) (workspace + workspaceOffset)), 0x102);
  if (effect != ((void *) 0))
  {
    allocWorkSlot(effect, 0, 8, 7);
    workArea = *((void **) (((u8 *) effect) + 0xAC));
    if (workArea == ((void *) 0))
    {
      sub_080C31E0(arg0, *((s32 *) (((u8 *) arg0) + 0x24)));
      return;
    }
    zero2 = 0;
    *((s16 *) workArea) = zero2;
    *((s32 *) (((u8 *) workArea) + 4)) = 0x080CF444;
    xPos = state->x;
    if (xPos < 0)
    {
      xPos += 0xFFFF;
    }
    spawnX = xPos >> 0x10;
    *((s16 *) (((u8 *) effect) + 0x4C)) = spawnX;
    yPos = state->y;
    if (yPos < 0)
    {
      yPos += 0xFFFF;
    }
    spawnY = (yPos >> 0x10) + 0x17;
    *((s16 *) (((u8 *) effect) + 0x54)) = spawnY;
    *((s16 *) (((u8 *) effect) + 0x5C)) = getSpriteFacingSign((s32) sprite);
  }
}
