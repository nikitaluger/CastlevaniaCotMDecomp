struct Timer
{
  u8 handler;
  u16 frames;
  u16 elapsed;
  s32 data;
  u8 finished;
};
extern struct 
{
  u8 _pad[0x606];
  u8 field606;
  u8 _pad2[0x18C2 - 0x607];
} gMainWorkspace;
extern void startEffectTimer(struct Timer *timer, u8 handler, s32 data);
extern void releaseActorEffectParts(void *);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
void sub_080749E4(void *arg0)
{
  u8 *self = (u8 *) arg0;
  u8 *work = *((u8 **) (self + 0x6C));
  u8 *workData = work + 4;
  u8 *sprite = *((u8 **) (self + 0x38));
  u8 v;
  *((u32 *) (workData + 0x2C)) = 0;
  *((u32 *) (workData + 0x30)) = 0;
  *((u32 *) (workData + 0x34)) = 0;
  *((u32 *) (workData + 0x38)) = 0;
  *((u32 *) (workData + 0x3C)) = 0;
  *((u32 *) (workData + 0x18)) = *((u32 *) (self + 0x24));
  *((u32 *) (self + 0x24)) = (u32) releaseActorEffectParts;
  v = gMainWorkspace.field606;
  work[0x55] = v;
  switch (work[0x55])
  {
    case 0x21:

    case 0x28:

    case 0x29:

    case 0x2A:
      *((u32 *) (sprite + 0x24)) = (u32) 0x0849A2A0;
      startEffectTimer((struct Timer *) (workData + 0x1C), 0, (s32) 0x0849A3A0);
      break;

    case 0x27:
      *((u32 *) (sprite + 0x24)) = (u32) 0x0849A2A0;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x0849A3B8);
      break;

    case 0x33:
      *((u32 *) (sprite + 0x24)) = (u32) 0x0849ACB4;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x0849ACFC);
      *((u32 *) (sprite + 0x1C)) = (u32) 0x80000404;
      return;

    case 0x34:
      *((u32 *) (sprite + 0x24)) = (u32) 0x0849BA50;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x0849BB00);
      break;

    case 0x38:
      *((u32 *) (sprite + 0x24)) = (u32) 0x0849F218;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x0849F288);
      break;

    case 0xA1:
      *((u32 *) (sprite + 0x24)) = (u32) 0x08475720;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x084757E0);
      break;

    case 0xA3:
      *((u32 *) (sprite + 0x24)) = (u32) 0x084A308C;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x084A310C);
      break;

    case 0xA6:
      *((u32 *) (sprite + 0x24)) = (u32) 0x084A5628;
      startEffectTimer((struct Timer *) (work + 0x20), 0, (s32) 0x084A56A0);
      break;

    default:
      break;

  }

  {
    u32 zero;
    *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) = 0;
    {
      s32 *paramPtr = (s32 *) 0x08671BB0;
      u8 *cmdArray = self + 0x18;
      sub_080C31E4(cmdArray, self + 0x22, *paramPtr);
      *((u8 *) ((self + ((*((s16 *) (self + 0x22))) * 2)) + 0x19)) += 1;
      cmdArray = cmdArray + ((*((s16 *) (self + 0x22))) * 2);
      sub_080C31E0(self, *((void **) ((*((u32 *) (self + 0x14))) + ((*((u8 *) cmdArray)) * 4))));
    }
  }
}

