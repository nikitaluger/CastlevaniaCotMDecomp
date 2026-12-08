extern s32 checkGlobalStateChange(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void advanceRoomScroll(void *, s32);
extern void playSound(s32);
extern void _call_via_r1(void *, s32);
extern void startScriptStep(void *, void *, s32);

extern s32 gScriptCmdCallbackTable;

struct SaveData { u8 _0[0x1510]; u8 parity; };
extern struct SaveData gMainWorkspace;

struct State6E9CC {
  u32 field0;
  u32 field4;
  u32 field8;
  u32 fieldC;
  u32 field10;
  u8 _14[0x28];
  u8 *child; /* 0x3C */
};

void sub_0806E9CC(u8 *actor)
{
  u8 *work = *(u8 **)(actor + 0x6C);
  struct State6E9CC *state = (struct State6E9CC *)(work + 4);
  u8 *sprite = *(u8 **)(actor + 0x38);
  u16 field84;
  u8 mode;
  u32 *callbacks;

  if (checkGlobalStateChange(actor, sprite, state) != 0)
    return;

  state->field10--;
  if (state->field10 != 0)
    return;

  {
    u32 ws = (u32)&gMainWorkspace;
    u32 off173A = 0x173A;
    mode = *(u8 *)(ws + off173A);
  }
  if ((u8)(mode - 16) > 1)
  {
    _call_via_r1(actor, *(s32 *)(actor + 0x24));
    return;
  }

  advanceRoomScroll(actor, 0);

  field84 = *(u16 *)(actor + 0x84);

  {
    u32 ws = (u32)&gMainWorkspace;
    u32 off;
    if (field84 == 2)
      off = 0x1744;
    else
      off = 0x1728;
    state->field0 = *(u32 *)(ws + off);
  }

  {
    u32 ws = (u32)&gMainWorkspace;
    u32 off;
    if (field84 == 2)
      off = 0x1748;
    else
      off = 0x172C;
    state->field4 = *(u32 *)(ws + off) + 0xFFEC0000;
  }

  setSpriteScreenPosition(sprite, state);

  {
    u8 *p = sprite + 0x2A;
    *p |= 0x40;
  }

  *(u32 *)(sprite + 0x24) = 0x084729A4;

  {
    u8 *tmp = *(u8 **)(actor + 0x28);
    u8 *spr2 = *(u8 **)(tmp + 0x38);
    u16 flip = *(u16 *)(spr2 + 2) & 0x10;
    if (flip != 0)
      *(u16 *)(sprite + 2) |= 0x10;
    else
      *(u16 *)(sprite + 2) &= 0xFFEF;
  }

  {
    u8 *child = state->child;
    child[1] = ((u8 *)&gMainWorkspace)[0x1510] & 5;
  }

  {
    u16 flip2 = *(u16 *)(sprite + 2) & 0x10;
    if (flip2 != 0)
      state->field8 = 0xFFF80000;
    else
      state->field8 = 0x00080000;
  }

  if (field84 == 1)
    state->fieldC = 0xFFFFFFFE;
  else
    state->fieldC = 0;

  playSound(0x8F);

  *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
  callbacks = (u32 *)&gScriptCmdCallbackTable;
  startScriptStep(actor + 0x18, actor + 0x22, *callbacks);
}
