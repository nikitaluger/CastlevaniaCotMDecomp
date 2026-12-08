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

void sub_0805273C(u8 *self) {
    u8 *parent;
    u8 *work;
    u8 *anim;
    u8 *obj;
    u8 *counter;
    u32 *callback;
    s32 dir;

    parent = *(u8 **)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    anim = work + 0x34;
    stepAnimationTrack(parent, anim);
    if (*(u16 *)(parent + 0x28) == 6) {
        if (*(u8 *)(self + 0x6C) == 0) {
            *(u8 *)(self + 0x6C) = 1;
            obj = spawnBudgetedEffect(gMainWorkspace.parent, 328);
            counter = self + 0x70;
            if (obj != 0) {
                *(s32 *)(obj + 0x4C) = *(s32 *)(work + 8);
                *(s32 *)(obj + 0x5C) = *(s32 *)(work + 0xC) + 0xFFE80000;
                dir = (*(u16 *)(parent + 2) & 16) != 0 ? 1 : -1;
                *(u8 *)(obj + 0x6C) = dir;
                *(u8 *)(obj + 0x70) = *counter;
            }
            *counter += 1;
        }
    }
    if ((*(u8 *)anim & 2) != 0) {
        if (*(u8 *)(self + 0x70) > 1) {
            setAnimationFrame(parent, anim, 3, 0);
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
            callback = (u32 *)0x08671BD0;
            sub_080C31E8((s32)(self + 0x18), (s32)(self + 0x22), 1, *callback);
        } else {
            *(u8 *)(self + 0x6C) = 0;
            setObjectAnimationFrame(parent, anim, 5, 0);
        }
    }
}
