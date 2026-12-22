struct S02025FF0_48654 {
    u8 _0[0x174C];
    s32 targetX;
    s32 targetY;
};
extern struct S02025FF0_48654 gMainWorkspace;

s32 getAngleFromDelta(s32, s32);
void advanceMotion(void *, s32);
void setSpriteFlip(void *, s32);
void setPolarOffset(void *, ...);
s32 getAngleTurnDirection(s32, s32);
void applyHomingContactRecoil(void *, void *, void *, void *);
s32 sub_080C31E0(s32, s32);
void invokeScriptStep(void *, void *, s32);

/*
 * Per-frame update of a homing entity: computes the angle from itself to its
 * target using the trig table, turns its motion angle toward it, applies
 * deceleration, refreshes the polar position, motion vector and sprite flip,
 * handles contact recoil, and finally advances the script when its speed runs
 * out.
 */
void updateHomingMotion(u8 *actor)
{
    void *sprite;
    void *state;
    void *anim;
    void *motion;
    s32 *trigTable;
    s32 dx;
    s32 dy;
    s32 targetAngle;

    sprite = *(void **)(actor + 0x38);
    state = *(void **)(actor + 0x3C);
    anim = (u8 *)state + 0x34;
    motion = (u8 *)state + 0x48;
    trigTable = (s32 *)0x08671BFC;

    dx = gMainWorkspace.targetX + (((sub_080C31E0(*(s32 *)((u8 *)motion + 0x0C) + 0x4000, *trigTable) >> 8) << 14));
    dy = gMainWorkspace.targetY + (((sub_080C31E0(*(s32 *)((u8 *)motion + 0x0C), *trigTable) >> 8) << 14));
    dy -= *(s32 *)((u8 *)state + 0x0C);
    dx -= *(s32 *)((u8 *)state + 0x08);

    targetAngle = getAngleFromDelta(dy, dx);
    *(s32 *)((u8 *)motion + 0x08) += getAngleTurnDirection(*(s32 *)((u8 *)motion + 0x08), targetAngle) << 9;
    *(s32 *)((u8 *)motion + 0x04) += 0xFFFFF400;

    setPolarOffset(state, *(s32 *)((u8 *)motion + 0x08), *(s32 *)((u8 *)motion + 0x04));
    advanceMotion(state, 0);
    setSpriteFlip(sprite, *(s32 *)((u8 *)motion + 0x08));
    applyHomingContactRecoil(sprite, anim, state, motion);

    if (*(s32 *)((u8 *)motion + 0x04) <= 0)
    {
        void **handlerTable;

        *(s32 *)((u8 *)motion + 0x04) = 0;
        setPolarOffset(state, *(s32 *)((u8 *)motion + 0x08), 0);
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        handlerTable = (void **)0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *handlerTable);
    }
}
