extern void startEffectTimer(s32, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];

/* Initialises an entity's state and sprite: installs a data table and update
 * params, clears a sprite flag and timer, then advances the script step and
 * dispatches the matching callback. */
/**
 * Starts a scripted entity: installs its sprite data and update params, clears a sprite flag and
 * starts the effect timer, then runs the current script command and dispatches its handler from the
 * callback table.
 */
void beginScriptExecution(void *entity)
{
  u8 *ctx = (u8 *)entity;
  u8 *state = *((u8 **)(ctx + 0x6C));
  u8 *actor = state + 4;
  u8 *sprite = *((u8 **)(ctx + 0x38));
  u8 zeroByte;
  u16 spriteFlags;
  *((s32 *)(sprite + 0x24)) = 0x085042D4;
  startEffectTimer((s32)(state + 0x20), 0, (s32)0x08504364);
  spriteFlags = (*((u16 *)(sprite + 0x02))) & 0xFFEF;
  zeroByte = 0;
  *((u16 *)(sprite + 0x02)) = spriteFlags;
  *((s32 *)(state + 0x04)) = 0x00400000;
  *((s32 *)(actor + 0x04)) = 0x00870000;
  *((u8 *)((ctx + ((*((s16 *)(ctx + 0x22))) * 2)) + 0x19)) = zeroByte;
  {
    s32 *handlerTable = gScriptCallbackTable;
    invokeScriptStep(ctx + 0x18, ctx + 0x22, *handlerTable);
  }
  *((u8 *)((ctx + ((*((s16 *)(ctx + 0x22))) * 2)) + 0x19)) += 1;
  {
    u8 *commandPtr = ctx + 0x18;
    s16 commandIndex = *((s16 *)(ctx + 0x22));
    commandPtr += commandIndex * 2;
    sub_080C31E0(ctx, *((void **)((*((u32 *)(ctx + 0x14))) + ((*commandPtr) * 4))));
  }
}
