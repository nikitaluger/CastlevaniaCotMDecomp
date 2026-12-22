extern void forceAnimationFrame(s32 arg0, void *arg1, s32 arg2, u8 arg3);
extern void sub_080A55AC(void *arg0);
extern void sub_080A56D8(void);
extern void sub_080A5608(void);
extern void sub_080A5734(s32 arg0, s32 arg1, s32 arg2);
extern void SetWorkspaceFlagsByState(s32 arg0);
extern void invokeScriptStep(void *arg0, void *arg1, s32 arg2);
extern u8 D_08101C60[];
extern u32 gScriptCallbackTable[];

/* Boss attack-phase step: play the animation for the current phase from the
 * phase table, wake the boss's three part groups (actor types 0x192, 0x195 and
 * 0x193), move the attached object to the boss position, play the attack cue,
 * then clear the script byte and advance the script. */
/**
 * Runs one step of the boss attack phase: plays the phase's animation from the phase animation table,
 * wakes the boss's three part groups, moves the attached object to the boss position, sets the
 * workspace state and advances the script.
 */
void bossAttackPhaseStep(void *boss) {
    u8 *base = (u8 *)boss;
    s32 spriteObj = *(s32 *)(base + 0x38);
    u8 *work = *(u8 **)(base + 0x3C);
    u8 *animData = work + 0x34;
    u8 *body = work + 0x48;
    u8 *phaseAnimTable = D_08101C60;
    s32 phaseIndex = *(s32 *)(work + 0x48);
    s32 phaseOffset = phaseIndex * 4;
    u8 *phaseEntry = phaseAnimTable + 2;
    s16 animId = *(s16 *)(phaseEntry + phaseOffset);

    forceAnimationFrame(spriteObj, animData, animId, 0);
    sub_080A55AC(base);
    sub_080A56D8();
    sub_080A5608();
    {
        s32 attachedObj = *(s32 *)(body + 0x4C);
        s32 posX = *(s32 *)(work + 0x08);
        s32 posY = *(s32 *)(work + 0x0C);
        sub_080A5734(attachedObj, posX, posY);
    }
    SetWorkspaceFlagsByState(0x0E);
    {
        s16 scriptStep = *(s16 *)(base + 0x22);
        *(u8 *)(base + scriptStep * 2 + 0x19) = 0;
    }
    {
        u32 *scriptTable = gScriptCallbackTable;
        invokeScriptStep(base + 0x18, base + 0x22, *scriptTable);
    }
}
