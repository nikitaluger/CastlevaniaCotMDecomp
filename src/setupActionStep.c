/* Load an actor's per-action parameters from tables indexed by its action byte
 * (self+0x4C) into its work struct, then step and dispatch its behavior script. */
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

struct ActionParam {
  u32 value;
  u32 unused;
};
extern struct ActionParam gActionParamTable[];
extern s32 gActionStepTable[];

/* Load an actor's per-action parameters from tables indexed by its action byte into its work struct, then step and dispatch its behavior script. */ void setupActionStep(void *actor)
{
  u8 *actorBytes = (u8 *) actor;
  u8 *work = *((u8 **) (actorBytes + 0x3C));
  u8 *stateByte;
  u8 *scriptPtr;
  s32 *dispatchArg;
  u32 zero;
  u32 param;
  stateByte = work + 0xEF;
  zero = 0;
  *stateByte = 2;
 do { *((u32 *) (work + 0xE8)) = zero; param = gActionParamTable[*((u8 *) (actorBytes + 0x4C))].value; } while (0);
  *((u32 *) (work + 0x10C)) = param;
  *((s32 *) (work + 0x118)) = -gActionStepTable[*((u8 *) (actorBytes + 0x4C))];
  *((u32 *) (work + 0x110)) = zero;
  *((u8 *) (work + 0x120)) = zero;
  *((u32 *) (work + 0x114)) = 0x300;
  *((u8 *) ((actorBytes + ((*((s16 *) (actorBytes + 0x22))) * 2)) + 0x19)) = zero;
  dispatchArg = (s32 *) 0x08671BB0;
  scriptPtr = actorBytes + 0x18;
  invokeScriptStep(scriptPtr, actorBytes + 0x22, *dispatchArg);
  *((u8 *) ((actorBytes + ((*((s16 *) (actorBytes + 0x22))) * 2)) + 0x19)) += 1;
  scriptPtr = scriptPtr + ((*((s16 *) (actorBytes + 0x22))) * 2);
  sub_080C31E0(actor, *((void **) ((*((u32 *) (actorBytes + 0x14))) + ((*((u8 *) scriptPtr)) * 4))));
}
