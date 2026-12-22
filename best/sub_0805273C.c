struct S_02025FF0 {
    u8 _0x000[0x1870];
    u32 parent;
};
extern struct S_02025FF0 gMainWorkspace;

void stepAnimationTrack(void *, void *);
void *spawnBudgetedEffect(u32, s32);
void setAnimationFrame(void *, void *, s32, s32);
void setObjectAnimationFrame(void *, void *, s32, s32);
void sub_080C31E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct Rec_sub_0805273C_parent {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x24];
    u16 m28;
} Rec_sub_0805273C_parent;
typedef struct Rec_sub_0805273C_obj {
    u8 pad0[0x4C];
    s32 m4C;
    u8 pad50[0xC];
    s32 m5C;
    u8 pad60[0xC];
    u8 m6C;
    u8 pad6D[0x3];
    u8 m70;
} Rec_sub_0805273C_obj;
void sub_0805273C(u8 *self) {
    Rec_sub_0805273C_parent *parent;
    u8 *work;
    u8 *anim;
    Rec_sub_0805273C_obj *obj;
    u8 *counter;
    u32 *callback;
    s32 dir;

    do {
    parent = *(u8 **)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    anim = work + 0x34;
    } while (0);
    stepAnimationTrack(parent, anim);
    if (parent->m28 == 6) {
        if (*(u8 *)(self + 0x6C) == 0) {
            *(u8 *)(self + 0x6C) = 1;
            obj = spawnBudgetedEffect(gMainWorkspace.parent, 328);
            counter = self + 0x70;
            if (obj != 0) {
                obj->m4C = *(s32 *)(work + 8);
                dir = *(s32 *)(work + 0xC); obj->m5C = dir + 0xFFE80000;
                {
                    s32 chosen;
                    if ((parent->m2 & 16) != 0) {
                        chosen = 1;
                    } else {
                        chosen = -1;
                    }
                    dir = chosen;
                }
                obj->m6C = dir;
                obj->m70 = *counter;
            }
            *counter += 1;
        }
    }
    if ((*(u8 *)anim & 2) != 0) {
        if (*(u8 *)(self + 0x70) > 1) {
            setAnimationFrame(parent, (work + 0x34), 3, 0);
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
            callback = (u32 *)0x08671BD0;
            sub_080C31E8((s32)(self + 0x18), (s32)(self + 0x22), 1, *callback);
        } else {
            *(u8 *)(self + 0x6C) = 0;
            setObjectAnimationFrame(parent, anim, 5, 0);
        }
    }
}
