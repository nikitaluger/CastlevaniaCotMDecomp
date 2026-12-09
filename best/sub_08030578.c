extern void _call_via_r1(void *, void *);
extern void startScriptStep(void *, void *, void *, s32);
extern void *gScriptCmdCallbackTable;

void sub_08030578(void *arg0)
{
  u8 *script;
  u8 *attacker;
  u8 *attack;
  u8 *attackData34;
  u8 *attackData48;
  u16 flags;
  u16 flagValue;
  script = (u8 *) arg0;
  attacker = *(u8 **) (script + 0x38);
  attack = *(u8 **) (script + 0x3C);
  attackData34 = attack + 0x34;
  attackData48 = attack + 0x48;
  flags = *(u16 *) (script + 0x6C);
  if ((flags & 0x10) != 0)
  {
    _call_via_r1(script, *(void **) (script + 0x24));
    return;
  }
  if ((flags & 4) == 0)
  {
    return;
  }
  if ((flags & 1) != 0)
  {
    *(s32 *) (attackData48 + 4) = 0xFFFFC000;
    *(s32 *) (attackData48 + 8) = 0x80 << 14;
    setObjectAnimationFrame((s32) attacker, attackData34, 13, 1);
  }
  else
  {
    *(s32 *) (attackData48 + 4) = 0xFFFFC000;
    *(s32 *) (attackData48 + 8) = 0xFFFFE000;
    setObjectAnimationFrame((s32) attacker, attackData34, 22, 1);
  }
  *(s32 *) (attack + 8) = ((s32) (*(s16 *) (script + 0x4C))) << 16;
  *(s32 *) (attack + 12) = ((s32) (*(s16 *) (script + 0x54))) << 16;
  if (*(s16 *) (script + 0x5C) > 0)
  {
    *(s32 *) (attackData48 + 4) = -(*(s32 *) (attackData48 + 4));
    attack = (void *) *(u16 *) (attacker + 2); flagValue = (u32) attack | 0x10;
  }
  else
  {
    flagValue = *(u16 *) (attacker + 2) & 0xFFFF;
  }
  *(u16 *) (attacker + 2) = flagValue;
  *(u8 *) (attacker + 0x2A) |= 0x40;
  *(u16 *) (attackData48 + 0) = 75;
  *(u16 *) (attackData48 + 2) = 0U;
  {
    u8 *stepState;
    stepState = (u8 *) ((((u32) (*(s16 *) (script + 0x22))) * 2) + ((u32) script));
    stepState[0x19] = 0;
  }
  {
    void **callbacks = &gScriptCmdCallbackTable;
    startScriptStep(script + 0x18, script + 0x22, *callbacks, 0U);
  }
}
