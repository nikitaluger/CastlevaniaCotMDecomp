struct Ws475
{
  u8 unk0[0x24];
  s32 mode;
  u8 unk28[2];
  u16 flags;
  u8 unk2C[0x14EE - 0x2C];
  u8 stage;
  u8 sfxSel;
  u8 unk14EF[0x1510 - 0x14EF];
  u8 animFlag;
};
extern struct Ws475 gMainWorkspace;

struct Cam475
{
  u8 unk0[0x146E];
  u16 flags;
};
extern struct Cam475 gCameraState;

extern s32 syncViewPosition(void *, void *);
extern void resetActionResultState(void *, void *, void *, void *);
extern void resetActorForm(void *, void *);
extern void playSound(s32);
extern void setEntityForm(void *, void *, s32);
extern void sub_0806AB04(void *, void *, void *, void *);
extern void sub_0806A884(void *, void *);
extern u16 sub_0806BCD8(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern s32 stepDelayTimer(void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);

void sub_08064368(u8 *enemy)
{
  u8 *work = *((u8 **) (enemy + 0x6C)) + 4;
  u8 *target = *((u8 **) (enemy + 0x38));
  u8 *workState = work;
  u8 *gameFlags = (u8 *) 0x02025368;

  if (syncViewPosition(work, work) != 0)
  {
    return;
  }

  do { do { do { do { resetActionResultState(enemy, target, workState, workState); } while (0); } while (0); } while (0);

  if ((*((u32 *) (workState + 0x74)) & 7) == 0)
  {
    s32 sound = 0x6C;
    if (gMainWorkspace.sfxSel == 0x58)
    {
      sound = 0xEE;
    }
    playSound(sound);
  }

  (*((s32 *) (work + 0x74)))++;

  {
    u16 entryIndex = *((u16 *) (work + 0x2C));
    u8 *entry = ((u8 *) 0x080DFBFC) + entryIndex * 8;
    u32 *spriteSlot = (u32 *) (work + 0x130);

    *((u16 *) (((u8 *) (*spriteSlot)) + 6)) = *((u16 *) entry);
    *((u16 *) (((u8 *) (*spriteSlot)) + 8)) = *((u16 *) (entry + 2));
    *((u16 *) (((u8 *) (*spriteSlot)) + 10)) = *((u16 *) (entry + 4));
    *((u16 *) (((u8 *) (*spriteSlot)) + 12)) = *((u16 *) (entry + 6));
    ((u8 *) (*spriteSlot))[1] = gMainWorkspace.animFlag & 1;

    {
      u16 condition = (gMainWorkspace.mode != 0)
          ? (gMainWorkspace.flags & (*((u16 *) (gameFlags + 0x3BC))))
          : (gCameraState.flags & (*((u16 *) (gameFlags + 0x3BC))));
      if (condition == 0)
      {
        do { resetActorForm(target, work); } while (0);
        (enemy + ((*((s16 *) (enemy + 0x22))) * 2))[0x19] = 0;
        sub_080C31E8(enemy + 0x18, enemy + 0x22, 4, *((s32 *) 0x08671BD0));
      }
    }
  }

  sub_0806AB04(enemy, target, work, workState);

  if ((*((s32 *) (work + 0x40)) == 0) && (*((s32 *) (work + 0x4C)) == 0))
  {
    setEntityForm(target, work, 16);
    (enemy + ((*((s16 *) (enemy + 0x22))) * 2))[0x19] = 0;
    sub_080C31E8(enemy + 0x18, enemy + 0x22, 3, *((s32 *) 0x08671BD0));
  }

  sub_0806A884(target, workState);

  {
    u16 result = sub_0806BCD8(enemy, target, work, workState);
    *((s32 *) (work + 0xC4)) = result;
    if (result != 0)
    {
      (enemy + ((*((s16 *) (enemy + 0x22))) * 2))[0x19] = 0;
      sub_080C31E8(enemy + 0x18, enemy + 0x22, *((s32 *) (work + 0xC4)), *((s32 *) 0x08671BD0));
    }
  }

  stepDelayTimer(work + 0x28, target);
  sub_0806C6B0(enemy, target, work, workState); } while (0);
}
