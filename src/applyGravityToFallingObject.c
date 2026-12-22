extern void stepDelayTimer(void *, void *);
extern void sub_08005E80(s32);
extern void sub_0806D588(void *, void *);
extern void spawnKind2CEntity(void *, s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
struct S_02025FF0_88774
{
  u8 _0[0x1754];
  s32 minCounter;
};
extern struct S_02025FF0_88774 gMainWorkspace;

/* Apply gravity to a falling object; when it passes the floor limit, spawn an
 * effect, play a sound and raise a script event, then update the sprite. */
/* Apply gravity to a falling object; when it passes the floor limit, spawn an effect, play a sound and raise a script event, then update the sprite. */ void applyGravityToFallingObject(u8 *entity)
{
  u8 *entityBody = *((u8 **) (entity + 0x6C));
  u8 *delayTimer = entityBody + 4;
  u8 *sprite = *((u8 **) (entity + 0x38));
  u8 *position = delayTimer;
  s32 newY;
  s32 *scriptEventPtr;
  u32 stepOffset;

  *((s32 *) (position + 0xC)) = (*((s32 *) (position + 0xC))) + (0x80 << 5);
  *((s32 *) (entityBody + 4)) = (*((s32 *) (entityBody + 4))) + (*((s32 *) (position + 8)));
  newY = (*((s32 *) (position + 4))) + (*((s32 *) (position + 0xC)));
 do { *((s32 *) (position + 4)) = newY; if (newY > 0x7FFFFF) { *((s32 *) (position + 0xC)) = (s32) 0xFFFF8000; spawnKind2CEntity(entity, 0x20000003, *((s32 *) (entityBody + 4)), newY); if (gMainWorkspace.minCounter <= 4) { gMainWorkspace.minCounter = 5; } sub_08005E80(0x1A1); stepOffset = *((s16 *) (entity + 0x22)); stepOffset <<= 1; stepOffset += (u32) entity; *((u8 *) (stepOffset + 0x19)) = 0; scriptEventPtr = (s32 *) 0x08671BB0; invokeScriptStep(entity + 0x18, entity + 0x22, *scriptEventPtr); } stepDelayTimer(delayTimer + 0x1C, sprite); } while (0);
  sub_0806D588(sprite, position);
}
