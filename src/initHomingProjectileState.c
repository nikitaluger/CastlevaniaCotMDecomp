extern void startEffectTimer(void *a, s32 b, void *c);
extern void stepDelayTimer(void *a, void *b);
extern void sub_0806D588(void *a);
extern void sub_080C31E0(void *a, void *b);
extern void startScriptStep(void *a, void *b, void *c);
extern u32 gScriptCmdCallbackTable;
struct P38
{
  u8 _0[2];
  u16 f2;
  u8 _4[0x20];
  u32 f24;
};
/* Initializes a homing projectile: sets up child velocities, spawns an effect timer, resets position fields, and posts a script step. */ void initHomingProjectileState(void *actor)
{
  u8 *child = *((u8 **) (((u8 *) actor) + 0x6C));
  u8 *childData = child + 4;
  struct P38 *effect = *((struct P38 **) (((u8 *) actor) + 0x38));
  u8 *effectPos;
  s16 idx;
  u8 *msgBase;
  effect->f24 = 0x08509598;
  effectPos = child + 0x20;
  startEffectTimer(effectPos, 0, (void *) 0x08509680);
  stepDelayTimer(effectPos, effect);
  effect->f2 |= 0x10;
  *((u32 *) (child + 4)) = 0x01080000;
  *((u32 *) (childData + 4)) = 0x007F0000;
  *((u32 *) (childData + 8)) = 0xFFFE0000;
  *((vu32 *) (childData + 0x0C)) = 0;
  sub_0806D588(effect);
  *((u8 *) ((((u8 *) actor) + ((*((s16 *) (((u8 *) actor) + 0x22))) * 2)) + 0x19)) = 0;
  {
    u32 *pBB0 = &gScriptCmdCallbackTable;
    msgBase = ((u8 *) actor) + 0x18;
    do { do { do { startScriptStep(msgBase, ((u8 *) actor) + 0x22, (void *) (*pBB0)); } while (0); } while (0); } while (0);
    idx = *((s16 *) (((u8 *) actor) + 0x22));
    (*((u8 *) (((idx * 2) + ((u8 *) actor)) + 0x19)))++;
    idx = *((s16 *) (((u8 *) actor) + 0x22));
    msgBase += idx * 2;
    {
      u8 b = *msgBase;
      void **tbl = *((void ***) (((u8 *) actor) + 0x14));
      do { do { do { sub_080C31E0((u8 *) actor, tbl[b]); } while (0); } while (0); } while (0);
    }
  }
}
