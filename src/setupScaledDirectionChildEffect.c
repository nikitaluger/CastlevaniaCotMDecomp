extern void startEffectTimer(void *, s32, s32);
extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *);
extern s16 scalePercentSaturate16(u16, s32);
extern void _call_via_r1(void *, s32);
extern void startScriptStep(void *, void *, s32);
extern u8 gGameStatus[];
extern u8 gScaledDirectionChildAnimTable[];
extern u8 gScaledDirectionChildTimerScript[];
extern s32 gScriptCmdCallbackTable;

/* Render layer allocated for the scaled-direction child effect. The first
 * 0x14 bytes are the shared sprite-layer layout (mode/active/layer/priority,
 * tile and affine/palette words, owner object); 0x16/0x18 are extra timers. */
struct ScaledDirectionLayer {
  u8 mode;
  u8 active;
  u8 layer;
  u8 priority;
  u16 tileIndex;
  u16 affine0;
  u16 affine1;
  u16 affine2;
  u16 affine3;
  u16 palette;
  void *object;
  u8 _12[2];
  u16 timerA;
  u16 timerB;
  u8 _1A[0x24 - 0x1A];
  void *animData;
};
struct EffectGraphic { u8 _0[4]; void *f4; };

/* Effect object: the work block starts at +4 of the pointer stored in the
 * owner's +0x6C slot. +0x2C is the allocated layer, +0x18/+0x24/+0x2C/... are
 * optional effect pointers; +0x04/+0x10/+0x18 hold graphics/callback words. */
struct ScaledDirectionWork {
  u8 _0[4];
  void *f4;
  u8 _1[0x10 - 8];
  void *f10;
  u8 _2[0x18 - 0x14];
  void *f18;
  u8 _3[0x2C - 0x1C];
  struct ScaledDirectionLayer *layer;
  void *f30;
  void *f34;
  void *f38;
  void *f3C;
};

/* Script owner that drives the effect: +0x14 step-handler table, +0x22 step
 * index, +0x38 main object, +0x6C work slot, +0x7C/+0x8C/+0x9C graphics and
 * callback pointers. */
struct ScriptOwner {
  u8 _0[0x14];
  void *f14;
  u8 _1[0xA];
  s16 f22;
  void *f24;
  u8 _2[0x10];
  void *f38;
  u8 _3[0x30];
  void *f6C;
  u8 _4[0x0C];
  void *f7C;
  u8 _5[0xC];
  void *f8C;
  u8 _6[0xC];
  void *f9C;
};
struct ScriptStep { u8 _0[0x19]; u8 done; };

/* Allocate a render layer for the child effect and fill it from the shared
 * game-status parameters, wiring its owner/sprite pointers; on allocation
 * failure run the cleanup callback. Finally clear this script step's done
 * byte, run the completion callback and dispatch the next step handler. */
void setupScaledDirectionChildEffect(struct ScriptOwner *self)
{
  void *effectObj;
  struct ScaledDirectionWork *work;
  void *mainObj;
  u8 *params;
  struct ScaledDirectionLayer *layer;
  s32 zero;
  u32 stepOffset;
  effectObj = self->f6C;
  work = (struct ScaledDirectionWork *)((u8 *)effectObj + 4);
  mainObj = self->f38;
  params = gGameStatus;
  layer = allocEffectPart();
  work->layer = layer;
  if (layer == NULL) {
    cleanupFailedEffectSpawn(self);
    return;
  }
  zero = 0;
  work->f30 = (void *)zero;
  work->f34 = (void *)zero;
  work->f38 = (void *)zero;
  work->f3C = (void *)zero;
  layer->active = zero;
  work->layer->layer = 2;
  work->layer->priority = 8;
  work->layer->tileIndex = params[0xC1 * 4];
  work->layer->affine0 = 0x14;
  work->layer->affine1 = 0x14;
  work->layer->affine2 = zero;
  work->layer->affine3 = zero;
  work->layer->palette = scalePercentSaturate16(*(u16 *)(params + 0x2E2), 0x7A);
  work->layer->timerA = 0x3C;
  work->layer->timerB = 0x58;
  work->layer->object = mainObj;
  work->f18 = self->f24;
  self->f24 = (void *)0x0808449D;
  ((struct ScaledDirectionLayer *)mainObj)->animData = (void *)gScaledDirectionChildAnimTable;
  startEffectTimer((u8 *)effectObj + 0x20, 0, (s32)gScaledDirectionChildTimerScript);
  ((struct EffectGraphic *)effectObj)->f4 = self->f7C;
  work->f4 = self->f8C;
  work->f10 = self->f9C;
  ((struct ScriptStep *)((u8 *)self + self->f22 * 2))->done = zero;
  {
    s32 *callbackTable = &gScriptCmdCallbackTable;
    u8 *stepBase = (u8 *)self + 0x18;
    startScriptStep(stepBase, (u8 *)self + 0x22, *callbackTable);
    ((struct ScriptStep *)((u8 *)self + self->f22 * 2))->done++;
    stepOffset = self->f22 * 2;
    _call_via_r1(self, *(s32 *)((u8 *)self->f14 + *(u8 *)((u32)stepBase + stepOffset) * 4));
  }
}
