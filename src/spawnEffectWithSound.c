struct C250Entry { s32 a; s32 b; };
extern struct C250Entry gEffectOffsets[];
extern u8 gEffectTypes[];
extern void spawnEffectAt(s32, s32, u16);
extern void spawnVariant2Effect(s32, s32, u16);
extern void sub_0803C5F4(u32, u16 *, u8, u8, s32, s32, s32, s32);
extern void playSound(u16);
extern void _call_via_r1(void *, void *);

void spawnEffectWithSound(void *actor) {
  u8 *actorBytes = (u8 *)actor;
  u16 *sprite = *(u16 **)(actorBytes + 0x38);
  u8 *actorState = *(u8 **)(actorBytes + 0x3C);
  u8 *emitter = actorState + 0x48;
  s32 offsetX, offsetY;
  if (sprite[1] & 0x10)
  {
    offsetX = -gEffectOffsets[(emitter[4])].a;
  }
  else
  {
    offsetX = gEffectOffsets[(emitter[4])].a;
  }
  offsetY = gEffectOffsets[(emitter[4])].b;
  switch (gEffectTypes[(emitter[4])])
  {
    case 0:
    spawnVariant2Effect(*(s32 *)(actorState + 8) + offsetX, *(s32 *)(actorState + 0xC), 8);
    break;
    case 1:
    spawnEffectAt(*(s32 *)(actorState + 8) + offsetX, *(s32 *)(actorState + 0xC), 8);
    break;
  }
  sub_0803C5F4(0xC, sprite, 1, 2, *(s32 *)(actorState + 8) + offsetX, *(s32 *)(actorState + 0xC) + offsetY, 0xC00, 0x14002800);
  playSound(0x89);
  _call_via_r1(actorBytes, *(void **)(actorBytes + 0x24));
}
