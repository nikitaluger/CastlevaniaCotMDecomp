struct S_02025FF0_49EBC {
    u8 _0[0x174C];
    u32 f174C;
    u32 f1750;
};
extern struct S_02025FF0_49EBC gMainWorkspace;
extern void *gScriptCmdCallbackTable;
extern s32 getAngleFromDelta(s32, s32);
extern void advanceMotion(void *, s32);
extern void setAnimationReq(void *, void *, void *, s32);
extern s32 advanceAnimationOffset(void *, void *, void *, void *);
extern void sub_0804A650(void *, void *, void *);
extern void startScriptStep(void *, void *, void *);

/* Steps an enemy's attack decision: after its AI update, if its one-shot flag
 * is clear and the angle to the player falls in the firing window (mirrored
 * when facing the other way), it triggers the attack, sets the flag and calls
 * the notify callback. */
/* Steps an enemy's attack decision */ void stepEnemyAttackDecision(u8 *object) {
    void *sprite = *(void **)(object + 0x38);
    u8 *state = *(u8 **)(object + 0x3C);
    u8 *pose = state + 0x34;
    u8 *ctrl = state + 0x48;
    u32 firedFlag;
    s32 angle;
    advanceMotion(state, 0);
    sub_0804A650(object, state, ctrl);
    if (advanceAnimationOffset(sprite, pose, state, ctrl) != 0) {
        firedFlag = *(u8 *)(ctrl + 9);
        if (firedFlag == 0) {
            angle = getAngleFromDelta(gMainWorkspace.f1750 - *(s32 *)(state + 0xC), gMainWorkspace.f174C - *(s32 *)(state + 8));
            if (*(u16 *)(sprite + 2) & 0x10) {
                angle = (0x8000 - angle) & 0xFFFF;
            }
            if ((u32)(angle + 0xFFFFA7FF) <= 0xFFE) {
                *(u8 *)(ctrl + 9) = 1;
                setAnimationReq(sprite, pose, ctrl, 0xC);
                (object + *(s16 *)(object + 0x22) * 2)[0x19] = (u8)firedFlag;
                {
                    void **callback = &gScriptCmdCallbackTable;
                    startScriptStep(object + 0x18, object + 0x22, *callback);
                }
            }
        }
    }
}
