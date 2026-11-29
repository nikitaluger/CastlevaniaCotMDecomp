extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern void sub_0807964(void);
extern void sub_0805FBE4(void *, u16);
typedef struct Rec_sub_08087018_a
{
  u8 pad0[0x6C];
  void *m6C;
} Rec_sub_08087018_a;
typedef struct Rec_sub_08087018_gw
{
  u8 pad0[0x14];
  u32 m14;
  u32 m18;
  u8 pad1C[0xC];
  u16 m28;
  u8 pad2A[0xA];
  u16 m34;
  u8 pad36[0x38C];
  u16 m3C2;
  u8 pad3C4[0x10E0];
  u8 m14A4;
  u8 pad14A5[0x33];
  u16 m14D8;
  u16 m14DA;
  u8 pad14DC[0x11];
  u8 m14ED;
  u8 pad14EE[0x22E];
  void *m171C;
  u8 pad1720[0x8];
  u32 m1728;
  u8 pad172C[0xE];
  u8 m173A;
  u8 pad173B[0x16D];
  u8 m18A8;
  u8 pad18A9[0xCACF];
  u16 mE378;
} Rec_sub_08087018_gw;
typedef struct Rec_sub_08087018_o
{
  u8 pad0[0x2];
  u16 m2;
} Rec_sub_08087018_o;
inline static u32 inline_fn(Rec_sub_08087018_gw *arg0)
{
  return arg0->m18;
}

void sub_08087018(Rec_sub_08087018_a *a)
{
  u8 *st4;
  Rec_sub_08087018_gw *gw;
  u8 *gs;
  unsigned short idx;
  do
  {
    st4 = (void *) a->m6C; st4 = (void *) (((char *) st4) + ((s32) 4));
  }
  while (0);
  gs = gGameStatus;
  gw = gMainWorkspace;
  gw->m34 = 0;
  idx = (*((u32 *) gw->m18)) - 1;
  if (idx > 0x62)
  {
    return;
  }
  switch (idx)
  {
    case 0:
      if (gw->m173A != 4)
    {
      return;
    }
      break;

    case 1:
      if ((*gw).m1728 > (*((u32 *) (inline_fn(gw) + 4))))
    {
      gw->m34 = 0x20;
      *((u32 *) (gMainWorkspace + 0x1724)) = 0x11;
      return;
    }
      break;

    case 2:
      sub_0805FBE4(a, *((u16 *) (gw->m18 + 4)));
      gw->m14 = gw->m14 + 1;
      gw->m18 = gw->m18 + 8;
      return;

    case 3:
    {
      unsigned long long c;
      c = gw->m14A4;
      if (c == 0x82)
      {
        gw->m14D8 = 0xFFF4;
        {
          volatile short repair_store_value = 3;
          gw->m14DA = repair_store_value;
        }
        return;
      }
      if (c == 0x83)
      {
        gw->mE378 = 0x14D8;
        return;
      }
      if (c != 0)
      {
        return;
      }
      break;
    }

    case 4:
    {
      short c;
      c = gw->m14ED;
      if (c == 0)
      {
        gw->m34 = 0;
        break;
      }
      if (((double) (gw->m28 & gw->m3C2)) == 0)
      {
        gw->m34 = gw->m3C2;
      }
      if (gw->m14ED == 0)
      {
        break;
      }
      return;
    }

    case 5:
      gw->m34 = *((u16 *) (inline_fn(gw) + 4));
      break;

    case 6:
    {
      Rec_sub_08087018_o *o;
      o = gw->m171C;
      do
      {
        if (((*((u32 *) ((gs + 0x1270) + ((gw->m18A8 + 1) << 6)))) << 20) > gw->m1728)
        {
          o->m2 |= 0x10;
        }
        else
        {
          o->m2 = o->m2 & 0xFFEF;
        }
      }
      while (0);
      return;
    }

    case 7:
      *((u8 *) st4) = 0;
      return;

    case 8:

    case 9:

    case 10:

    case 11:

    case 12:

    case 13:

    case 14:

    case 15:

    case 16:

    case 17:

    case 18:

    case 19:

    case 20:

    case 21:

    case 22:

    case 23:

    case 24:

    case 25:

    case 26:

    case 27:

    case 28:

    case 29:

    case 30:

    case 31:

    case 49:

    case 50:

    case 51:

    case 52:

    case 53:

    case 54:

    case 55:

    case 56:

    case 57:

    case 58:

    case 59:

    case 60:

    case 61:

    case 62:

    case 63:

    case 64:

    case 65:

    case 66:

    case 98:
      return;

    default:
      return;

  }

  gw->m14 = gw->m14 + 1;
  gw->m18 = inline_fn(gw) + 4;
}

