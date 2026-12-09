extern u8 gMainWorkspace[];

typedef struct {
    u8 pad0[0x38];
    u8 *m38;
    u8 *m3C;
} Arg0;

typedef struct {
    u8 pad0[8];
    s32 m8;
    s32 mC;
} Sub;

typedef struct {
    u8 pad0[0x4C];
    s32 m4C;
    u8 pad50[0x0C];
    s32 m5C;
    u8 pad60[0x0C];
    u8 m6C;
    u8 pad6D[3];
    u8 m70;
} Obj;

void sub_080B73AC(void *arg0, s32 arg1) {
    Sub *r4;
    Obj *obj;
    s32 v;
    u32 off;

    r4 = (Sub *)((Arg0 *)arg0)->m3C;
    off = 0x1870;
    if (off == 0) off = 0;
    obj = (Obj *)spawnBudgetedEffect(*(s32 *)(gMainWorkspace + off), 0x1C8);
    if (obj != NULL) {
        do { obj->m4C = r4->m8;
        obj->m5C = r4->mC + 0xFFEA0000;
        v = (*(u16 *)(((Arg0 *)arg0)->m38 + 2) & 0x10) ? 1 : -1;
        obj->m6C = v; } while (0);
        obj->m70 = arg1;
obj->m6C = v;
    }
}
