extern void *spawnBudgetedEffect(void *, s32);
struct S4
{
  s32 a;
  s32 b;
  s32 c;
  s32 d;
};
extern struct S4 D_080CF490;
/**
 * Spawn one effect for this actor's script step: when the step command byte (0x28 or 0x50) selects an
 * offset pair, spawn effect 0x106 and place it at the work target position offset by that pair,
 * mirrored by the sprite's facing bit.
 */
void spawnStepEffect(u8 *actor, u8 *sprite, u8 *work)
{
  s32 offsetIndex;
  void *spriteRef;
  s32 offsets[4];
  s32 value;
  s32 scratch;
  void *effect;
  u8 *offsetPtr;
  s32 *scratchPtr;
  u8 *offsetsMid;
  offsetIndex = -1;
  spriteRef = sprite;
  *(struct S4 *)offsets = D_080CF490;
  scratch = *((u8 *) ((actor + (((s32) (*((s16 *) (actor + 0x22)))) * 2)) + 0x19));
  if (scratch == 0x28)
  {
    offsetIndex = 0;
  }
  if (scratch == 0x50)
  {
    offsetIndex = 1;
  }
  if (offsetIndex >= 0)
  {
    scratchPtr = &scratch;
    effect = spawnBudgetedEffect(actor, 0x106);
    if (effect != 0)
    {
      scratch = offsets[offsetIndex * 2];
      value = *((s32 *) (work + 8));
      if (!((*((u16 *) (((u8 *) spriteRef) + 2))) & 0x10))
      {
        *((s32 *) (effect + 0x4C)) = value - scratch;
      }
      else
      {
        *((s32 *) (effect + 0x4C)) = (value) + ((*scratchPtr));
      }
      offsetsMid = ((u8 *) offsets) + 4;
      value = (offsetIndex * 8); offsetPtr = offsetsMid + value;
      *((s32 *) (effect + 0x5C)) = (*((s32 *) (work + 0xC))) + (*((s32 *) offsetPtr));
    }
  }
}
