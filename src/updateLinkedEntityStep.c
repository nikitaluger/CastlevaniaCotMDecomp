#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
M2C_UNK startScriptOnce(void *, s32, s32);
M2C_UNK setFacingDirection(void *, s32);
M2C_UNK advanceObjectFrame(void *, void *);
M2C_UNK invokeScriptStep(void *, void *, s32);
/* Updates a linked entity's state/facing, clears a state field, and (when a flag
 * exceeds 0x10 and the entity is idle) applies a type change and fires a callback. */
/**
 * Drives this actor's linked entity: advances its object frame, updates its facing from the work
 * config, clears a state field and, once the script step counter passes 0x10 and the entity is idle,
 * starts its next script and advances the step.
 */
void updateLinkedEntityStep(void *actor)
{
  u8 linkedType;
  void *work;
  void *linked;
  void *state;
  s32 *callbackTable;
  work = *((void **) (((s8 *) actor) + 0x3C));
  state = work + 0x48;
  linked = *((void **) (((s8 *) actor) + 0x4C));
  advanceObjectFrame(work, linked);
  if ((*((s32 *) (((s8 *) state) + 0x64))) != 0)
  {
    if (1)
    {
    }
    setFacingDirection(linked, *((s32 *) (((s8 *) work) + 8)));
    if (1)
    {
    }
  }
  *((s32 *) (((s8 *) state) + 0x4C)) = 0;
  if (((u32) (*((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)))) > 0x10U)
  {
    linkedType = *((u8 *) (((s8 *) linked) + 0x25));
    if (linkedType == 0)
    {
      startScriptOnce(linked, 4, 0);
      *((u8 *) (((s8 *) (((*((s16 *) (((s8 *) actor) + 0x22))) * 2) + actor)) + 0x19)) = linkedType;
      callbackTable = (s32 *) 0x08671BB0;
      invokeScriptStep(actor + 0x18, actor + 0x22, *callbackTable);
    }
  }
}
