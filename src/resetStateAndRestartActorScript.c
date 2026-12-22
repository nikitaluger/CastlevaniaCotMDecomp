struct GlobalState { u8 _pad[0x0C]; s32 field_0xC; };
void clearActorPool(s32);
void clearScratchBuffer(void);
void resetObjectPool(void);
void resetWorkState(void);
void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;
static inline u8 zero8(void) { u8 v = 0; return v; }
static inline u16 zero16(void) { u16 v = 0; return v; }

/* Reset global work/gfx state, then restart this actor's current action script. */
/**
 * Resets the global work/graphics state, then restarts the actor's current action script. It clears a
 * region of the shared work buffer with a DMA3 fill, reinitialises the object and work pools, and
 * dispatches the actor's script step through the callback table.
 */
void resetStateAndRestartActorScript(void *actor)
{
  void *self = actor;
  s32 *workBuffer = (s32 *) 0x02021E90;
  register u8 zeroByte;
  register u16 zeroHalfword;
  s32 dmaFillValue;
  volatile s32 *dma3Regs;
  *((s32 *) (((s8 *) workBuffer) + 0x125C)) = -1;
  zeroByte = zero8();
  dmaFillValue = zeroByte;
  dma3Regs = (volatile s32 *) 0x040000D4;
  dma3Regs[0] = (s32) (&dmaFillValue);
  dma3Regs[1] = (s32) (((s8 *) workBuffer) + (0x93 << 5));
  dma3Regs[2] = 0x85000040;
  clearActorPool(dma3Regs[2]);
  {
    u16 *gfxState = (u16 *) 0x03000830;
    zeroHalfword = zero16();
    gfxState[2] = 0x00FF;
    gfxState[4] = 0x0010;
    resetObjectPool();
    clearScratchBuffer();
    resetWorkState();
    ((struct GlobalState *) 0x02025FF0)->field_0xC = zeroByte;
    {
      s32 actionIndex = *((s16 *) (((s8 *) self) + 0x22));
      *((u8 *) ((((s8 *) self) + (actionIndex * 2)) + 0x19)) = zeroHalfword;
    }
  }
  {
    s32 *scriptTable = (s32 *) 0x08671BB0;
    void *actionList = ((s8 *) self) + 0x18;
    void *indexPtr = ((s8 *) self) + 0x22;
    invokeScriptStep(actionList, indexPtr, *scriptTable);
  }
}
