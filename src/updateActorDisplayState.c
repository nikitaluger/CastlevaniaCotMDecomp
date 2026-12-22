s32 updateObjectDisplayState(void *spriteAttrs, void *state);
void sub_080B7550(u8 enable, s32 x, s32 y, s32 param0, s32 param1);
void sub_080C31E0(void *actor, void *handler);

/* Crossfade effect state at 0x03000830: two u16 colors at +4/+6. */
struct CrossfadeGfxState { u8 _0[4]; u16 colorA; u16 colorB; };

/* View of a scripted actor: command handler table at +0x14
 * (gActorScriptCmdTable), per-step command bytes at +0x18 with the step index
 * at +0x22, the transform owner at +0x28, sprite attributes at +0x38, display
 * work at +0x3C, the display flag at +0x4C and coordinate parameters at
 * +0x5C/+0x6C. */
struct ScriptedActorView
{
  u8 _0x00[0x14];
  u32 cmdTable;
  u8 _0x18[0x0A];
  s16 stepIndex;
  u8 _0x24[0x04];
  u32 coordObj;
  u8 _0x2C[0x0C];
  u32 sprite;
  u32 work;
  u8 _0x40[0x0C];
  u8 displayFlag;
  u8 _0x4D[0x0F];
  u32 coordParam0;
  u8 _0x60[0x0C];
  u32 coordParam1;
};

/** Per-frame update of a scripted actor's display state.
 *  Applies the display state and, when that frame was not handled, advances
 *  the actor's script step, runs the step's command handler from the command
 *  table and restores the step index. It then optionally loads the effect
 *  colors and pushes the actor's position and coordinate parameters into the
 *  camera/coordinate transform. */
void updateActorDisplayState(struct ScriptedActorView *actor)
{
  int cmdListOff;
  int indexOff;
  void *spriteAttrs;
  void *workState;
  void *coordObjPtr;
  u8 *transform;
  u8 *displayFlagPtr;
  s32 srcX;
  s32 srcY;
  u8 flag;

  spriteAttrs = (void *)actor->sprite;
  workState = (void *)actor->work;
  coordObjPtr = (void *)actor->coordObj;
  transform = *(u8 **)((u8 *)coordObjPtr + 0x3C);
  displayFlagPtr = (u8 *)actor + 0x4C;

  if (*displayFlagPtr != 0) {
    struct CrossfadeGfxState *fx = (struct CrossfadeGfxState *)0x03000830;
    fx->colorA = 0x3F44;
    fx->colorB = 0xA06;
  }

  if (updateObjectDisplayState(spriteAttrs, workState) == 0) {
    actor->cmdTable = 0x08670454;
    actor->stepIndex += 1;
    *((u8 *)(((u8 *)actor) + (actor->stepIndex * 2) + 0x19)) += 1;
    cmdListOff = 0x18;
    indexOff = actor->stepIndex * 2;
    sub_080C31E0(actor, *((void **)((((u32)(*((u8 *)(((u8 *)actor) + cmdListOff + indexOff)))) * 4) + actor->cmdTable)));
    actor->stepIndex -= 1;
  }

  srcX = *(s32 *)(transform + 8);
  srcY = *(s32 *)(transform + 0xC) + (s32)0xFFF00000;
  flag = *displayFlagPtr;
  sub_080B7550(flag, srcX, srcY, actor->coordParam0, actor->coordParam1);
}
