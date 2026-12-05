extern u8 gGameStatus[];
extern u8 D_02025FF0[];
extern u8 gRoomCounterAdjustTable[];
extern void setEntityForm(void *obj, void *work, s32 form);
extern void spawnEntity(s32 a, s32 b, s32 c, s32 d);
extern void recordSpawnEvent(void);
extern void playPhaseChangeSound(void);
extern void sub_08005E80(s32 sound);

#define FORMS(f0, f1, f2) \
    switch (a3) { \
    case 9: setEntityForm(a1, a2, f0); break; \
    case 10: \
    case 12: setEntityForm(a1, a2, f1); break; \
    case 11: setEntityForm(a1, a2, f2); break; \
    }

#define SUB_COST \
    { u32 *bp = (u32 *)(gs + 0x2CC); \
      s32 off = ((s32)gs[0x304] - 1) * 12 + ((s32)gs[0x305] - 1) * 120 + 4; \
      *bp -= *(u32 *)((u8 *)gRoomCounterAdjustTable + off); }





void sub_08085440(void *arg0, void *arg1, void *arg2, s32 arg3) {
char *__repair_addr;

    u8 *gs;
    void *a0;
    void *a1;
    void *a2;
    s32 a3;
    u8 *ws;
    a0 = arg0;
    a2 = arg2;
    a1 = arg1;
    
    a3 = arg3;
    gs = gGameStatus;
    do { do { ws = D_02025FF0; } while (0); } while (0);
    do { do { do { do { do { a3 = (s32)ws[0x14ED] - 0x11; } while (0); } while (0); } while (0); } while (0); } while (0);
    if ((u32)a3 > 0x49) goto def;
    switch (a3) {

    case 0: switch (a3) {      case 10:      case 12: setEntityForm(a1, a2, 0x37); break;      case 11: setEntityForm(a1, a2, 0x38); break;      case 9: setEntityForm(a1, a2, 0x36); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xC9);      playPhaseChangeSound();      return;
    case 1: switch (a3) {      case 9: setEntityForm(a1, a2, 0x39); break;      case 10:      case 12: setEntityForm(a1, a2, 0x3A); break;      case 11: setEntityForm(a1, a2, 0x3B); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xCA);      playPhaseChangeSound();      return;
    case 2: switch (a3) {      case 9: setEntityForm(a1, a2, 0x3C); break;      case 10:      case 12: setEntityForm(a1, a2, 0x3D); break;      case 11: setEntityForm(a1, a2, 0x3E); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xCB);      playPhaseChangeSound();      return;
    case 4: switch (a3) {      case 9: setEntityForm(a1, a2, 0x3F); break;      case 10:      case 12: setEntityForm(a1, a2, 0x40); break;      case 11: setEntityForm(a1, a2, 0x41); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xCD);      playPhaseChangeSound();      return;
    case 3: switch (a3) {      case 9: setEntityForm(a1, a2, 0x42); break;      case 10:      case 12: setEntityForm(a1, a2, 0x43); break;      case 11: setEntityForm(a1, a2, 0x44); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xCC);      playPhaseChangeSound();      return;
    case 6: switch (a3) {      case 9: setEntityForm(a1, a2, 0x45); break;      case 10:      case 12: setEntityForm(a1, a2, 0x46); break;      case 11: setEntityForm(a1, a2, 0x47); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xCF);      playPhaseChangeSound();      return;
    case 7: switch (a3) {      case 9: setEntityForm(a1, a2, 0x48); break;      case 10:      case 12: setEntityForm(a1, a2, 0x49); break;      case 11: setEntityForm(a1, a2, 0x4A); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xD0);      playPhaseChangeSound();      return;
    case 8: *(u32 *)(ws + 0x14F4) = 0; do { switch (a3) {      case 9: setEntityForm(a1, a2, 0x4B); break;      case 10:      case 12: setEntityForm(a1, a2, 0x4C); break;      case 11: setEntityForm(a1, a2, 0x4D); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xD1);      playPhaseChangeSound();      return;
    case 5: *(u32 *)(ws + 0x14F4) = 0; } while (0); do { do { switch (a3) {      case 9: setEntityForm(a1, a2, 0x4E); break;      case 10:      case 12: setEntityForm(a1, a2, 0x4F); break;      case 11: setEntityForm(a1, a2, 0x50); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xCE);      playPhaseChangeSound();      return;
    case 9: *(u32 *)(ws + 0x14F4) = 0; } while (0); } while (0); switch (a3) {      case 9: setEntityForm(a1, a2, 0x51); break;      case 10:      case 12: setEntityForm(a1, a2, 0x52); break;      case 11: setEntityForm(a1, a2, 0x53); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      sub_08005E80(0xD2);      playPhaseChangeSound();      return;
    case 48: switch (a3) {      case 9: setEntityForm(a1, a2, 0x5B); break;      case 10:      case 12: setEntityForm(a1, a2, 0x5C); break;      case 11: setEntityForm(a1, a2, 0x5D); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      *(u32 *)((u8 *)a2 + 0x70) = 0;      sub_08005E80(0xDD);      playPhaseChangeSound();      return;
    case 49: switch (a3) {      case 9: setEntityForm(a1, a2, 0x5E); break;      case 10:      case 12: setEntityForm(a1, a2, 0x5F); break;      case 11: setEntityForm(a1, a2, 0x60); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      *(u32 *)((u8 *)a2 + 0x70) = 0;      sub_08005E80(0xDE);      playPhaseChangeSound();      return;
    case 50: switch (a3) {      case 9: setEntityForm(a1, a2, 0x61); break;      case 10:      case 12: setEntityForm(a1, a2, 0x62); break;      case 11: setEntityForm(a1, a2, 0x63); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      *(u32 *)((u8 *)a2 + 0x70) = 0;      sub_08005E80(0xDF);      playPhaseChangeSound();      return;
    case 51: switch (a3) {      case 9: setEntityForm(a1, a2, 0x64); break;      case 10:      case 12: setEntityForm(a1, a2, 0x65); break;      case 11: setEntityForm(a1, a2, 0x66); break;      } spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); *(u32 *)((u8 *)a2+0x70)=0; playPhaseChangeSound(); return;
__repair_addr = (char *)(ws + 0x14F4);

    case 52: switch (a3) {      case 9: setEntityForm(a1, a2, 0x67); break;      case 10:      case 12: setEntityForm(a1, a2, 0x68); break;      case 11: setEntityForm(a1, a2, 0x69); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      *(u32 *)((u8 *)a2 + 0x70) = 0;      sub_08005E80(0xE1);      playPhaseChangeSound();      return;
    case 53: switch (a3) {      case 9: setEntityForm(a1, a2, 0x6A); break;      case 10:      case 12: setEntityForm(a1, a2, 0x6B); break;      case 11: setEntityForm(a1, a2, 0x6C); break;      }      spawnEntity((s32)a0, 0x31, 0x0A, 0x12);      SUB_COST      recordSpawnEvent();      *(u32 *)((u8 *)a2 + 0x70) = 0;      sub_08005E80(0xE2);      playPhaseChangeSound();      return;
    case 54: *(u32 *)(__repair_addr) = 0; switch (a3) {      case 9: setEntityForm(a1, a2, 0x70); break;      case 10:      case 12: setEntityForm(a1, a2, 0x71); break;      case 11: setEntityForm(a1, a2, 0x72); break;      } return;
    case 55: *(u32 *)(ws + 0x14F4) = 5; switch (a3) {      case 9: setEntityForm(a1, a2, 0x73); break;      case 10:      case 12: setEntityForm(a1, a2, 0x74); break;      case 11: setEntityForm(a1, a2, 0x75); break;      } return;
    case 56: switch (a3) {      case 9: setEntityForm(a1, a2, 0x76); break;      case 10:      case 12: setEntityForm(a1, a2, 0x77); break;      case 11: setEntityForm(a1, a2, 0x78); break;      } spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); *(u32 *)((u8 *)a2+0x70)=0; sub_08005E80(0xE5); playPhaseChangeSound(); return;
    case 57: *(u32 *)(ws + 0x14F4) = 0; switch (a3) {      case 9: setEntityForm(a1, a2, 0x79); break;      case 10:      case 12: setEntityForm(a1, a2, 0x7A); break;      case 11: setEntityForm(a1, a2, 0x7B); break;      } spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); *(u32 *)((u8 *)a2+0x70)=0; return;
    case 69: *(u32 *)(D_02025FF0 + 0x14F4) = 0; sub_08005E80(0x6B); playPhaseChangeSound(); switch (a3) {      case 9: setEntityForm(a1, a2, 0x6D); break;      case 10:      case 12: setEntityForm(a1, a2, 0x6E); break;      case 11: setEntityForm(a1, a2, 0x6F); break;      } return;
    case 73: *(u32 *)(ws + 0x14F4) = 0; sub_08005E80(0xF0); playPhaseChangeSound(); switch (a3) {      case 9: setEntityForm(a1, a2, 0x7C); break;      case 10:      case 12: setEntityForm(a1, a2, 0x7D); break;      case 11: setEntityForm(a1, a2, 0x7E); break;      } spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); return;
    case 70: *(u32 *)(ws + 0x14F4) = 0; sub_08005E80(0xED); playPhaseChangeSound(); switch (a3) {      case 9: setEntityForm(a1, a2, 0x11); break;      case 10:      case 12: setEntityForm(a1, a2, 0x12); break;      case 11: setEntityForm(a1, a2, 0x13); break;      } return;
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 72: recordSpawnEvent(); *(u32 *)(ws + 0x14F4) = 0; sub_08005E80(0x6B); playPhaseChangeSound(); switch (a3) {      case 9: setEntityForm(a1, a2, 0x11); break;      case 10:      case 12: setEntityForm(a1, a2, 0x12); break;      case 11: setEntityForm(a1, a2, 0x13); break;      } return;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
    case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
    case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41:
    case 42: case 43: case 44: case 45: case 46: case 47:
    case 58: case 59: case 60: case 61: case 71:
    default:
def: sub_08005E80(0x6B); playPhaseChangeSound(); switch (a3) {      case 9: setEntityForm(a1, a2, 0x11); break;      case 10:      case 12: setEntityForm(a1, a2, 0x12); break;      case 11: setEntityForm(a1, a2, 0x13); break;      } return;
    }
}
