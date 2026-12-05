extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern s32 findKindIndex(void);
extern void installUpdateHandler(void *, void *, void *);
extern void sub_080AA9C8(void *, void *, s32, s32);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void sub_080C31E0(void *, s32);
extern void startScriptStep(void *, void *, s32);
extern void releaseActorEffectSubObject(void);
struct S_02025FF0 { u8 _0[0x18C2]; u16 f18C2; };
extern struct S_02025FF0 gMainWorkspace;
extern u32 gScriptCmdCallbackTable;
extern u8 D_08102124[];
struct S_Obj {
  u8 _0[2]; u16 flags; u8 _1[0x14 - 4]; u32 handlers; u8 _2[0x22 - 0x18];
  s16 stepIndex; u32 failHandler; u8 _3[0x38 - 0x28]; u32 sprite; u32 motion;
  u8 _4[0x4C - 0x40]; u32 gfxIndex;
};
struct S_R6 { u16 attrs; u8 _0[0x1C - 2]; u32 kind; u8 _1[0x2A - 0x20]; u8 flags2A; };
struct S_R4 { u8 _0[0x1C]; u16 spriteId; u8 _1[0x22 - 0x1E]; u16 spriteBase; };

/* Spawns a child sprite for the actor, sets up motion/animation, then advances the script step. */
void spawnChildSpriteForActor(struct S_Obj *actor)
{
  struct S_R6 *childSprite;
  struct S_R4 *motionData;
  u8 *animStatus;
  s32 spriteKind;
  u8 *stepData;
  u32 stepOpcode;
  u32 scriptHandler;
  s16 stepIndex;
  u16 *stepWords;
  u16 *stepEntry;
  childSprite = allocSpriteObject();
  if (childSprite == NULL) goto fail;
  actor->sprite = (u32)childSprite;
  allocWorkSlot(actor, 0, 0x48, 0);
  if (actor->motion == 0) goto fail;
  childSprite->flags2A &= 0xBF;
  motionData = (struct S_R4 *)actor->motion;
  animStatus = ((u8 *)motionData) + 0x34;
  installUpdateHandler(actor, motionData, &releaseActorEffectSubObject);
  motionData->spriteId = 0x5F;
  spriteKind = findKindIndex();
  motionData->spriteBase = spriteKind;
  if ((spriteKind << 16) >= 0) goto init;
fail:
  sub_080C31E0(actor, actor->failHandler);
  return;
init:
  childSprite->attrs = childSprite->attrs | gMainWorkspace.f18C2;
  sub_080AA9C8(childSprite, animStatus, D_08102124[actor->gfxIndex], 2);
  setObjectAnimation(childSprite, animStatus, 0x2F, 1);
  actor->flags = actor->flags | 0x1000;
  stepIndex = actor->stepIndex;
  stepWords = (u16 *)actor;
  ((u8 *)(&stepWords[stepIndex]))[0x19] = 0;
  {
    u32 *timerCallbacks = &gScriptCmdCallbackTable;
    stepData = ((u8 *)actor) + 0x18;
    startScriptStep(stepData, ((u8 *)actor) + 0x22, *timerCallbacks);
  }
  stepIndex = actor->stepIndex;
  stepWords = (u16 *)actor;
  ((u8 *)(&stepWords[stepIndex]))[0x19] = ((u8 *)(&stepWords[stepIndex]))[0x19] + 1;
  stepIndex = actor->stepIndex;
  stepWords = (u16 *)stepData;
  stepEntry = &stepWords[stepIndex];
  stepOpcode = ((u8 *)stepEntry)[0];
  scriptHandler = *((u32 *)(((u8 *)actor->handlers) + (stepOpcode * 4)));
  sub_080C31E0(actor, scriptHandler);
}
