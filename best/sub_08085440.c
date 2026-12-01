extern u8 gGameStatus[];
extern u8 D_02025FF0[];
extern u8 D_080E47E8[];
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
      *bp -= *(u32 *)((u8 *)D_080E47E8 + off); }

#define FULL(f0, f1, f2, snd) \
    FORMS(f0, f1, f2) \
    spawnEntity((s32)a0, 0x31, 0x0A, 0x12); \
    SUB_COST \
    recordSpawnEvent(); \
    sub_08005E80(snd); \
    playPhaseChangeSound(); \
    return;

#define FULL_Z(f0, f1, f2, snd) \
    FORMS(f0, f1, f2) \
    spawnEntity((s32)a0, 0x31, 0x0A, 0x12); \
    SUB_COST \
    recordSpawnEvent(); \
    *(u32 *)((u8 *)a2 + 0x70) = 0; \
    sub_08005E80(snd); \
    playPhaseChangeSound(); \
    return;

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

    case 0: FULL(0x36,0x37,0x38,0xC9)
    case 1: FULL(0x39,0x3A,0x3B,0xCA)
    case 2: FULL(0x3C,0x3D,0x3E,0xCB)
    case 4: FULL(0x3F,0x40,0x41,0xCD)
    case 3: FULL(0x42,0x43,0x44,0xCC)
    case 6: FULL(0x45,0x46,0x47,0xCF)
    case 7: FULL(0x48,0x49,0x4A,0xD0)
    case 8: *(u32 *)(ws + 0x14F4) = 0; do { FULL(0x4B,0x4C,0x4D,0xD1)
    case 5: *(u32 *)(ws + 0x14F4) = 0; } while (0); do { do { FULL(0x4E,0x4F,0x50,0xCE)
    case 9: *(u32 *)(ws + 0x14F4) = 0; } while (0); } while (0); FULL(0x51,0x52,0x53,0xD2)
    case 48: FULL_Z(0x5B,0x5C,0x5D,0xDD)
    case 49: FULL_Z(0x5E,0x5F,0x60,0xDE)
    case 50: FULL_Z(0x61,0x62,0x63,0xDF)
    case 51: FORMS(0x64,0x65,0x66) spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); *(u32 *)((u8 *)a2+0x70)=0; playPhaseChangeSound(); return;
__repair_addr = (char *)(ws + 0x14F4);

    case 52: FULL_Z(0x67,0x68,0x69,0xE1)
    case 53: FULL_Z(0x6A,0x6B,0x6C,0xE2)
    case 54: *(u32 *)(__repair_addr) = 0; FORMS(0x70,0x71,0x72) return;
    case 55: *(u32 *)(ws + 0x14F4) = 5; FORMS(0x73,0x74,0x75) return;
    case 56: FORMS(0x76,0x77,0x78) spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); *(u32 *)((u8 *)a2+0x70)=0; sub_08005E80(0xE5); playPhaseChangeSound(); return;
    case 57: *(u32 *)(ws + 0x14F4) = 0; FORMS(0x79,0x7A,0x7B) spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); *(u32 *)((u8 *)a2+0x70)=0; return;
    case 69: *(u32 *)(D_02025FF0 + 0x14F4) = 0; sub_08005E80(0x6B); playPhaseChangeSound(); FORMS(0x6D,0x6E,0x6F) return;
    case 73: *(u32 *)(ws + 0x14F4) = 0; sub_08005E80(0xF0); playPhaseChangeSound(); FORMS(0x7C,0x7D,0x7E) spawnEntity((s32)a0,0x31,0x0A,0x12); SUB_COST recordSpawnEvent(); return;
    case 70: *(u32 *)(ws + 0x14F4) = 0; sub_08005E80(0xED); playPhaseChangeSound(); FORMS(0x11,0x12,0x13) return;
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 72: recordSpawnEvent(); *(u32 *)(ws + 0x14F4) = 0; sub_08005E80(0x6B); playPhaseChangeSound(); FORMS(0x11,0x12,0x13) return;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
    case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
    case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41:
    case 42: case 43: case 44: case 45: case 46: case 47:
    case 58: case 59: case 60: case 61: case 71:
    default:
def: sub_08005E80(0x6B); playPhaseChangeSound(); FORMS(0x11,0x12,0x13) return;
    }
}
