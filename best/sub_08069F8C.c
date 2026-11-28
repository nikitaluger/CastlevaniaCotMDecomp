s32 syncViewPosition(void *, void *);
void resetActionResultState(s32, s32, void *, void *);
void sub_0806AA64(void *, void *);
s32 stepDelayTimer(void *, void *);
s32 spawnEntity(void *, s32, s32, s32);
void sub_08003A6C(void *, s32);
void sub_0806F044(void *);
void sub_080C31E4(void *, void *, s32);
extern u8 gMainWorkspace[];
extern u8 D_080E141C[];
extern u32 D_080E4DF4[];
extern u32 D_080E4E08[];
extern u32 D_080E4E34[];
extern void *gMainObjTimerCallbacks;
void sub_08069F8C(void *arg0)
{
  void **__base_gMainObjTimerCallbacks;
  void *pgMainObjTimerCallbacks;
  u8 *r5 = (u8 *) arg0;
  u8 *r4 = *((u8 **) (r5 + 0x6C));
  u8 *r8 = r4 + 4;
  void *sl = *((void **) (r5 + 0x38));
  s32 i;
  if (syncViewPosition(sl, r8) != 0)
  {
    goto end;
  }
  __repair_rows: {
    resetActionResultState((s32) r5, (s32) sl, (void *) r8, (void *) r8);
  }
if (0) goto __repair_rows;
  {
    s32 val = *((s32 *) (r4 + 0x110));
    s32 cur = *((s32 *) (r8 + 4));
    s32 diff = val - cur;
    if (diff < 0)
    {
      i = (diff + 0xF); diff = i >> 4;
      *((s32 *) (r8 + 4)) = cur + diff;
    }
  }
  sub_0806AA64(sl, r8);
  if (stepDelayTimer(r4 + 0x2C, sl) != 0)
  {
    goto skip;
  }
  {
    u8 *base = D_080E141C;
    u32 off = 0xEA88;
    u8 state = *((u8 *) (base + off));
    u8 idx = state - 0x64;
    if (idx > 0x36)
    {
      goto def_label;
    }
    switch (idx)
    {
      case 0:
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        for (i = 0; i <= 4; i++)
      {
        s32 *ent = (s32 *) spawnEntity(r5, 0x4E, 0xA, 0x12);
        if (ent != 0)
        {
          ent[0x1F] = ((*((s32 *) r8)) + (i << 21)) + 0x00070004;
          ent[0x23] = (0x00E80000 - (*((s32 *) (((u8 *) sl) + 0x18)))) + (*((s32 *) (r8 + 4)));
          ent[0x27] = D_080E4DF4[i];
        }
      }

        goto def_label;

      case 1:
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        for (i = 0; i <= 2; i++)
      {
        s32 *ent = (s32 *) spawnEntity(r5, 0x4F, 0xA, 0x12);
        if (ent != 0)
        {
          ent[0x1F] = ((*((s32 *) r8)) + (i << 21)) + 0x00070004;
          ent[0x23] = ((*((s32 *) (r8 + 4))) + 0x000C0000) - (*((s32 *) (((u8 *) sl) + 0x18)));
          ent[0x27] = D_080E4E08[i];
        }
      }

        goto def_label;

      case 5:
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        for (i = 0; 0 <= 7; i++)
      {
        s32 *ent = (s32 *) spawnEntity(r5, 0x51, 0xA, 0x12);
        if (ent != 0)
        {
          ent[0x1F] = ((*((s32 *) r8)) + (i << 21)) + 0x00070004;
          ent[0x23] = ((*((s32 *) (r8 + 4))) + 0x000C0000) - (*((s32 *) (((u8 *) sl) + 0x18)));
          ent[0x27] = D_080E4E34[i];
        }
      }

        goto def_label;

      case 0x2D:
        spawnEntity(r5, 0x64, 0xA, 0x12);
        goto def_label;

      case 0x2E:
        spawnEntity(r5, 0x66, 0xA, 0x12);
        goto def_label;

      case 0x2F:
        spawnEntity(r5, 0x68, 0xA, 0x12);
        goto def_label;

      case 0x30:
        spawnEntity(r5, 0x6A, 0xA, 0x12);
        goto def_label;

      case 0x31:
        spawnEntity(r5, 0x6C, 0xA, 0x12);
        goto def_label;

      case 0x32:
        spawnEntity(r5, 0x6E, 0xA, 0x12);
        goto def_label;

      case 0x33:
        spawnEntity(r5, 0x70, 0xA, 0x12);
        goto def_label;

      case 0x34:
        spawnEntity(r5, 0x72, 0xA, 0x12);
        goto def_label;

      case 0x35:
      {
        s32 *ent = (s32 *) spawnEntity(r5, 0x74, 0xA, 0x12);
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        sub_0806F044((void *) ent);
        goto def_label;
      }

      case 0x36:
      {
        spawnEntity(r5, 0x76, 0xA, 0x12);
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x60;
        goto def_label;
      }

      default:
        def_label:
      break;


    }

  }
  {
    s16 idx2 = *((s16 *) (r5 + 0x22));
    *((((u8 *) r5) + (idx2 * 2)) + 0x19) = 0;
    __base_gMainObjTimerCallbacks = &gMainObjTimerCallbacks;
    pgMainObjTimerCallbacks = *__base_gMainObjTimerCallbacks;
    do { do { do { do { sub_080C31E4(r5 + 0x18, (void *) (r5 + 0x22), (s32) pgMainObjTimerCallbacks); } while (0); } while (0); } while (0); } while (0);
  }
  goto end;
  skip:
  {
    s16 idx2 = *((s16 *) (r5 + 0x22));
    pgMainObjTimerCallbacks = *__base_gMainObjTimerCallbacks;
    *((((u8 *) r5) + (idx2 * 2)) + 0x19) = 0;
    sub_080C31E4(r5 + 0x18, (void *) (r5 + 0x22), (s32) pgMainObjTimerCallbacks);
    resetActionResultState((s32) r5, (s32) sl, (void *) r8, (void *) r8);
  }

  end:
  return;

}

