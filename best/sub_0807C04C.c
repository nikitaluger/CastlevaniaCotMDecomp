#define SUBPTR ( *(u8 * volatile *)((u8 *)state + 0x2C) )
void *allocEffectPart(void *);
void cleanupFailedEffectSpawn(void *);
u16 scalePercentSaturate16(u16, s32);
void startEffectTimer(void *, s32, void *);
void releaseActorEffectParts(void);
void startScriptStep(void *, void *, void *);
void sub_080C31E0(void *, void *);

extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern u32 gScriptCmdCallbackTable[];

void sub_0807C04C(void *owner)
{
  u8 *actor;
  u8 *sprite;
  u8 *state;
  u8 *work;
  u8 *gameConfig;
  u8 *newPart;
  u16 upd2;
  actor = *((u8 **) (((u8 *) owner) + 0x6C));
  sprite = *((u8 **) (((u8 *) owner) + 0x38));
  state = 4 + actor;
  do { work = gMainWorkspace; } while (0);
  gameConfig = gGameStatus;

  newPart = (u8 *) allocEffectPart(actor);
  sprite = state + 0x2C;
  *((u8 **) sprite) = newPart;
  if (newPart == 0)
  {
    cleanupFailedEffectSpawn(owner);
    return;
  }
  *((u32 *) (state + 0x30)) = 0;
  *((u32 *) (state + 0x34)) = 0;
  *((u32 *) (state + 0x38)) = 0;
  *((u32 *) (state + 0x3C)) = 0;
  newPart[1] = work[0x1510] & 1;
  SUBPTR[2] = 2;
  SUBPTR[3] = 8;
  *((u16 *) (SUBPTR + 4)) = gameConfig[0x304];
  *((u16 *) (SUBPTR + 6)) = 1;
  *((u16 *) (SUBPTR + 8)) = 1;
  *((u16 *) (SUBPTR + 0x0A)) = 0;
  *((u16 *) (SUBPTR + 0x0C)) = 0;
  *((u16 *) (SUBPTR + 0x0E)) = scalePercentSaturate16(*((u16 *) (gameConfig + 0x2E2)), 0x3F);
  *((u16 *) (SUBPTR + 0x16)) = 0x1E;
  *((u16 *) (SUBPTR + 0x18)) = 0x5F;
  *((u32 *) (SUBPTR + 0x10)) = (u32) sprite;
  *((u32 *) (state + 0x18)) = *((u32 *) (((u8 *) owner) + 0x24));
  *((u32 *) (((u8 *) owner) + 0x24)) = (u32) releaseActorEffectParts;
  {
    u32 renderSize;
    renderSize = 0x400;
    *((u16 *) (sprite + 4)) = renderSize;
    *((u16 *) (sprite + 6)) = renderSize;
  }
  *((u16 *) (sprite + 8)) = 0;
  *((u32 *) (sprite + 0x24)) = (u32) 0x084E2568;
  startEffectTimer(actor + 0x20, 0, (void *)0x084E25E8);

  *((s32 *)(actor + 4)) = *((s32 *)(((u8 *)owner) + 0x7C));
  *((s32 *)(state + 4)) = *((s32 *)(((u8 *)owner) + 0x8C));
  {
    s32 coord;
    coord = *((s32 *)(actor + 4));
    if (coord > *((s32 *)0x02027718))
    {
do {
      sprite = state + 0x10;
      *((u16 *)(sprite + 2)) |= 0x10;
      *((s32 *)(actor + 4)) = coord + 0xFFFA0000;
      *((s32 *)sprite) = 0xFFFE0000;
} while (0);
}
    else
    {
      upd2 = *((u16 *)(sprite + 2));
      upd2 &= 0xFFEF;
      *((u16 *)(sprite + 2)) = upd2;
      *((s32 *)(actor + 4)) = coord + 0x00060000;
      *((s32 *)(state + 0x10)) = 0x00020000;
    }
  }
  *((s32 *)(state + 0x14)) = 0;

  {
    s16 scriptIdx;
    u8 *actorPtr;
    u8 *scriptPtr;
    u32 *timerCallbacks;
    actorPtr = (u8 *) owner;
    scriptIdx = *((s16 *) (actorPtr + 0x22));
    *((u8 *) ((actorPtr + (scriptIdx * 2)) + 0x19)) = 0;
    timerCallbacks = gScriptCmdCallbackTable;
    scriptPtr = actorPtr + 0x18;
    startScriptStep(scriptPtr, actorPtr + 0x22, (void *) (*timerCallbacks));
    scriptIdx = *((s16 *) (actorPtr + 0x22));
    *((u8 *) ((actorPtr + (scriptIdx * 2)) + 0x19)) += 1;
    scriptIdx = *((s16 *) (actorPtr + 0x22));
    scriptPtr += scriptIdx * 2;
    {
      u8 opcode;
      void **commandTable;
      opcode = *scriptPtr;
      commandTable = *((void ***) (actorPtr + 0x14));
      sub_080C31E0(owner, commandTable[opcode]);
    }
  }
}
