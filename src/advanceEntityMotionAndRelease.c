extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void stepDelayTimer(void *, void *);
extern void _call_via_r1(void *, void *);

struct S_02025FF0
{
  u8 _0[0x10];
  u32 flags10;
  u8 _14[0x14ED - 0x14];
  u8 state14ED;
  u8 _14EE[0x173A - 0x14EE];
  u8 state173A;
  u8 _173B[0x18C2 - 0x173B];
  u16 gfxFlag;
};
extern struct S_02025FF0 gMainWorkspace;

/* Advances an entity's motion by its attached velocity vector, syncs the
   sprite gfx flag and delay timer, and releases the entity through its +0x24
   callback when the area state flags say so or the sprite falls below the
   screen. */
void advanceEntityMotionAndRelease(void *entity)
{
  void *self = entity;
  void *child;
  u8 *motion;
  u8 *sprite;
  child = *((void **) (((u8 *) self) + 0x6C));
  motion = ((u8 *) child) + 4;
  sprite = *((u8 **) (((u8 *) self) + 0x38));
  if (((applyAreaSpecialBehavior(self, sprite, motion) > 0) || ((*((u32 *) (sprite + 0x14)) += *((u32 *) (motion + 8)), *((u32 *) (sprite + 0x18)) += *((u32 *) (motion + 0xC)), *((u16 *) (sprite + 0)) = gMainWorkspace.gfxFlag, stepDelayTimer(((u8 *) child) + 0x20, sprite), gMainWorkspace.state173A == 0x1C))) || ((gMainWorkspace.state14ED == 0) && (gMainWorkspace.flags10 != 0)))
  {
    _call_via_r1(self, *((void **) (((u8 *) self) + 0x24)));
    return;
  }
  if ((*((s32 *) (sprite + 0x18))) > 0xE00000)
  {
 do { _call_via_r1(self, *((void **) (((u8 *) self) + 0x24))); } while (0);
  }
}
