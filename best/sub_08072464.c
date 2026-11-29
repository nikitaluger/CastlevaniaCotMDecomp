#define STEP(id, CTX, OFF, T9, TA, TB) do {     ctx = (u8 *)(CTX);     off = (u32)(OFF);     b = *(u8 *)((u32)gMainWorkspace + off);     if (b == 9) goto a##id;     if (b < 9) sub_08072E74();     if (b == 0xA) goto c##id;     if (b == 0xB) goto d##id;     if (b == 0xC) goto c##id;     sub_08072E74();     goto e##id; a##id: sub_08072E5A((u8 *)state + 0x1C, off, (T9)); goto e##id; c##id: sub_08072E5A((u8 *)state + 0x1C, off, (TA)); goto e##id; d##id: sub_08072E5A((u8 *)state + 0x1C, off, (TB)); e##id: ; } while (0)
extern u8 gMainWorkspace[];
extern u8 gGameStatus[];
extern void *allocEffectPart(void);
extern void unlinkAndFreeObject(void *);
extern void cleanupFailedEffectSpawn(void *);
extern void sub_08072E5A(void *, s32, void *);
extern void sub_08072E74(void);
extern void sub_08072EBC(void);
void sub_08072464(struct ActionActor *actor)
{
  short __repair_constant = 5;
  u8 *state = ((u8 *) actor->extra) + 4;
  u32 savedCtx = *((u32 *) (((u8 *) actor) + 0x24));
  u8 *ctx = *((u8 **) (((u8 *) actor) + 0x38));
  u32 *parts = (u32 *) (state + 0x2c);
  s32 i;
  s32 n;
  u32 off;
  long long cmd;
  void *part;
  s32 b;
  parts[0] = 0;
  parts[1] = 0;
  parts[2] = 0;
  parts[3] = 0;
  parts[4] = 0;
  cmd = gMainWorkspace[0x14F0];
  state[0x51] = cmd;
  cmd = state[0x51];
  if (cmd > 0x4A)
  {
    if ((cmd == 0x56) || (cmd == 0x5A))
    {
      n = __repair_constant;
    }
    else
    {
      n = 1;
    }
  }
  else
    if (cmd >= 0x41)
  {
    n = __repair_constant;
  }
  else
    if (cmd == 0x16)
  {
    n = __repair_constant;
  }
  else
  {
    n = 1;
  }
  i = 0;
  for (;;)
  {
    if (i < n)
    {
      part = allocEffectPart();
      parts[i] = (u32) part;
      if (part == 0)
      {
        if (parts[0])
        {
          unlinkAndFreeObject((void *) parts[0]);
        }
        if (parts[1])
        {
          unlinkAndFreeObject((void *) parts[1]);
        }
        if (parts[2])
        {
          unlinkAndFreeObject((void *) parts[2]);
        }
        if (parts[3])
        {
          unlinkAndFreeObject((void *) parts[3]);
        }
        if (parts[4])
        {
          unlinkAndFreeObject((void *) parts[4]);
        }
        cleanupFailedEffectSpawn(actor);
        sub_08072EBC();
        return;
      }
      ((u8 *) part)[1] = 0;
      ((u8 *) part)[2] = 2;
      ((u8 *) part)[3] = 8;
      *((u16 *) (((u8 *) part) + 4)) = gGameStatus[0x304];
      *((u16 *) (((u8 *) part) + 6)) = 1;
      *((u16 *) (((u8 *) part) + 8)) = 1;
      *((u16 *) (((u8 *) part) + 0xA)) = 0;
      *((u16 *) (((u8 *) part) + 0xC)) = 0;
      *((u16 *) (((u8 *) part) + 0xE)) = 0;
      *((u32 *) (((u8 *) part) + 0x10)) = (u32) ctx;
      *((u16 *) (((u8 *) part) + 0x16)) = 0x1E;
      i++;
      continue;
    }
    break;
  }

  *((u32 *) ((((u8 *) actor->extra) + 4) + 0x18)) = savedCtx;
  *((u32 *) (((u8 *) actor) + 0x24)) = 0x0808449D;
  *((u32 *) (state + 0x54)) = 0;
  cmd = state[0x51];
  switch ((u32) (cmd - 0x11))
  {
    case 0:
      STEP(0, 0x084791C8, 0x173A, 0x08479430, 0x08479498, 0x08479464);
      break;

    case 1:
      STEP(1, 0x0847BC94, 0x173A, 0x0847BED4, 0x0847BF24, 0x0847BEFC);
      break;

    case 2:
      STEP(2, 0x0847F1F8, 0x173A, 0x0847F554, 0x0847F520, 0x0847F588);
      break;

    case 3:
      STEP(3, 0x0848296C, 0x173A, 0x084860CC, 0x084860B0, 0x08486080);
      break;

    case 4:
      STEP(4, 0x0848E750, 0x173A, 0x0848EB58, 0x0848EBF8, 0x0848EBA8);
      break;

    case 5:
      STEP(5, 0x08492144, 0x173A, 0x084923D4, 0x0849243C, 0x08492408);
      break;

    case 6:
      STEP(6, 0x08495C38, 0x173A, 0x08495F98, 0x08495FF8, 0x08495FC8);
      break;

    case 7:
      STEP(7, 0x08489960, 0x173A, 0x0848A030, 0x0848A0A0, 0x0848A070);
      break;

    case 8:
      STEP(8, 0x084AEC30, 0x173A, 0x084AEF08, 0x084AEECC, 0x084AEE90);
      break;

    case 9:
      STEP(9, 0x084B325C, 0x173A, 0x084B36E4, 0x084B371C, 0x084B36AC);
      break;

    case 48:
      STEP(48, 0x084B7340, 0x173A, 0x084B7588, 0x084B75B4, 0x084B75E0);
      break;

    case 49:
      STEP(49, 0x084CD578, 0x173A, 0x084CD70C, 0x084CD7C4, 0x084CD7A0);
      break;

    case 50:
      STEP(50, 0x084D8074, 0x173A, 0x084D81A0, 0x084D81D8, 0x084D81B0);
      break;

    case 51:
      STEP(51, 0x084D9900, 0x173A, 0x084D9A40, 0x084D9A80, 0x084D9A60);
      break;

    case 52:
      STEP(52, 0x0851C000, 0x173A, 0x0851C140, 0x0851C180, 0x0851C160);
 do { break; } while (0);

    case 53:
      STEP(53, 0x0851D000, 0x173A, 0x0851D140, 0x0851D180, 0x0851D160);
      break;

    case 54:
      STEP(54, 0x0851E000, 0x173A, 0x0851E140, 0x0851E180, 0x0851E160);
      break;

    case 55:
      STEP(55, 0x0851F000, 0x173A, 0x0851F140, 0x0851F180, 0x0851F160);
      break;

    case 56:
      STEP(56, 0x08520000, 0x173A, 0x08520140, 0x08520180, 0x08520160);
      break;

    case 57:
      STEP(57, 0x08521000, 0x173A, 0x08521140, 0x08521180, 0x08521160);
      break;

    case 73:
      STEP(73, 0x084D7C60, 0x173A, 0x084D7DA0, 0x084D7DE0, 0x084D7DC0);
      break;

    default:
      sub_08072E74();
      break;

  }

}
