s32 syncViewPosition(void *, void *);
void resetActionResultState(s32, s32, void *, void *);
void applyScrollOffsets(void *, void *);
s32 stepDelayTimer(void *, void *);
s32 spawnEntity(void *, s32, s32, s32);
void sub_08003A6C(void *, s32);
void sub_0806F044(void *);
void startScriptStep(void *, void *, s32);
extern u8 gMainWorkspace[];
extern u8 D_080E141C[];
extern u32 D_080E4DF4[];
extern u32 D_080E4E08[];
extern u32 D_080E4E34[];
extern void *gScriptCmdCallbackTable;
struct __rows_D_080E4DF4_4 { struct { u32 m0; } e[1]; };
void sub_08069F8C(void *arg0)
{
    int record_index;
    int unused_choice;
  u8 *r5;
  u8 *r4;
  u8 *r8;
  void *sl;
  s32 i;
  s32 i_5;
  s32 i_1;
  r5 = (u8 *) arg0;
  r4 = *((u8 **) (r5 + 0x6C));
  r8 = r4 + 4;
  sl = *((void **) (r5 + 0x38));
  if (syncViewPosition(sl, r8) != 0)
  {
    goto end;
  }
  {
    resetActionResultState((s32) r5, (s32) sl, (void *) r8, (void *) r8);
  }
  {
    s32 cur;
    s32 diff;
    i = *((s32 *) (r4 + 0x110));
    cur = *((s32 *) (r8 + 4));
    diff = i - cur;
    if (diff < 0)
    {
      diff = (diff + 0xF) >> 4;
      *((s32 *) (r8 + 4)) = cur + diff;
    }
  }
  applyScrollOffsets(sl, r8);
  if (stepDelayTimer(r4 + 0x2C, sl) != 0)
  {
    goto skip;
  }
  {
    u8 *base;
    u8 off;
    u8 state;
    u8 idx;
    base = D_080E141C;
    off = 0xEA88;
    state = *((u8 *) (base + off));
    idx = state - 0x64;
    if (idx > 0x36)
    {
      goto def_label;
    }
    switch (idx)
    {
      case 0:
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        sub_08003A6C(r8 + 0x28, 0);
        do { do { i = 0; } while (0); } while (0);
        loop_goto_1:
        if (i <= 4)
        {
        s32 *ent;
        ent = (s32 *) spawnEntity(r5, 0x4E, 0xA, 0x12);
        if (ent != 0)
        {
          (void)&record_index;
          record_index = 0x1F;
          unused_choice = arg0 ? 1 : 2;
          ent[record_index] = ((*((s32 *) r8)) + (i << 21)) + 0x00070004;
          ent[0x23] = (0x00E80000 - (*((s32 *) (((u8 *) sl) + 0x18)))) + (*((s32 *) (r8 + 4)));
          ent[0x27] = ((((struct __rows_D_080E4DF4_4 *)D_080E4DF4)->e[i].m0));
        }
            do { do { do { i++; } while (0); } while (0); } while (0);
            goto loop_goto_1;
        }

        goto def_label;

      case 1:
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        for (i_1 = 0; i_1 <= 2; i_1++)
      {
        s32 *ent;
        ent = (s32 *) spawnEntity(r5, 0x4F, 0xA, 0x12);
        if (ent != 0)
        {
          ent[record_index] = ((*((s32 *) r8)) + (i_1 << 21)) + 0x00070004;
          ent[0x23] = (((*((s32 *) (r8 + 4))) - (*((s32 *) (((u8 *) sl) + 0x18)))) + 0x000C0000);
          ent[0x27] = (*(u32 *)((((unsigned short)i_1) << 2) + (u8 *)D_080E4E08));
        }
      }

        goto def_label;

      case 5:
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        for (i_5 = 0; 0 <= 7; i_5++)
      {
        s32 *ent;
        ent = (s32 *) spawnEntity(r5, 0x51, 0xA, 0x12);
        if (ent != 0)
        {
s32 __repair_branch_i_0;

          __repair_branch_i_0 = ((i_5 << 21) + (*((s32 *) r8))); ent[record_index] = __repair_branch_i_0 + 0x00070004;
          ent[0x23] = ((*((s32 *) (r8 + 4))) - ((*((s32 *) (((u8 *) sl) + 0x18))) - 0x000C0000));
          ent[0x27] = D_080E4E34[i_5];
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
        s32 *ent;
        ent = (s32 *) spawnEntity(r5, 0x74, 0xA, 0x12);
        sub_08003A6C(r8 + 0x28, 0);
        *((s32 *) (r8 + 0xB8)) = 0x3C;
        sub_0806F044((void *) ent);
        goto def_label;
      }

      case 0x36:
      {
        *((s32 *) (r8 + 0xB8)) = 0x60;
        spawnEntity(r5, 0x76, 0xA, 0x12);
        do { sub_08003A6C(r8 + 0x28, 0); } while (0);
        goto def_label;
      }

      default:
        def_label:
      break;


    }

  }
  {
    u16 idx2;
    idx2 = *((s16 *) (r5 + 0x22));
    *((((u8 *) r5) + (idx2 * 2)) + 0x19) = 0;
    startScriptStep(r5 + 0x18, (void *) (r5 + 0x22), (s32) gScriptCmdCallbackTable);
  }
  goto end;
  skip:
  {
    s16 idx2;
    idx2 = *((s16 *) (r5 + 0x22));
    *((((u8 *) r5) + (idx2 * 2)) + 0x19) = 0;
    do { startScriptStep(r5 + 0x18, (void *) (r5 + 0x22), (s32) gScriptCmdCallbackTable); } while (0);
    resetActionResultState((s32) r5, (s32) sl, (void *) r8, (void *) r8);
  }

  end:
  return;

}

