extern void sub_08011460(s32, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void advanceMotion(void *, s32);
extern void *gScriptStepCallbacks;

/* Updates the enemy's velocity from its animation command byte and recomputes motion; resets animation on high command. */ void updateEnemyVelocity(u8 *self) {
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *anim = work + 0x34;
    u8 *body = work + 0x48;
    s32 old;
    s32 saved;
    u8 cmd;

    sub_08011460(sprite, anim, *(s32 *)(body + 0x10));
    old = *(s32 *)(work + 0x48);
    saved = *(s32 *)(body + 4);
    cmd = *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19);
    if (cmd <= 0x13) {
        s32 v = old + 0xC00;
        *(s32 *)(work + 0x48) = v;
        if (v > 0xFFFF) *(s32 *)(work + 0x48) = 0x10000;
    } else if (cmd > 0x28) {
        s32 v = old - 0xC00;
        *(s32 *)(work + 0x48) = v;
        if (v > 0) goto join;
        *(s32 *)(work + 0x48) = 0;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            void **slot = &gScriptStepCallbacks;
            sub_080C31E8(self + 0x18, self + 0x22, 1, (s32)*slot);
        }
    }
join:
    if (old != *(s32 *)body || saved != *(s32 *)(body + 4)) {
        s32 m = *(s32 *)body >> 8;
        *(s32 *)(work + 0x10) = m * *(s32 *)(body + 0xC);
        *(s32 *)(work + 0x14) = m * *(s32 *)(body + 8);
    }
    advanceMotion(work, 0);
}
