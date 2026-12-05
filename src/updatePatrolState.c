s32 signOf(s32);
s32 getSpriteFacingSign(s32);
s32 rollProbability(s16);
void raiseTurnChance(s32, s32);
void lowerTurnChance(s32, s32);
void startScriptStep(void *, void *, u32);

struct S_02025FF0_174C { u8 _0x000[0x174C]; u32 referenceX; };
extern struct S_02025FF0_174C gMainWorkspace;
extern u32 gScriptCmdCallbackTable;

/* Patrol AI: ticks a countdown; on expiry it randomly nudges the turn chance,
 * steps around the reference point within bounds, applies facing speed, resets
 * the countdown, clears a state byte and invokes the script command callback. */
void updatePatrolState(void *patroller) {
    void *sprite;
    u8 *motion;
    u8 *control;
    s32 step;
    u8 clear;
    u8 *actor = (u8*)patroller;

    sprite = *(void **)(actor + 0x38);
    motion = *(u8 **)(actor + 0x3C);
    control = motion + 0x48;
    *(u16 *)(control + 0x16) = *(u16 *)(control + 0x16) - 1;
    if ((s16)*(u16 *)(control + 0x16) < 0) {
        if (rollProbability((s16)*(s16 *)(control + 0x28)) == 1) {
            step = 0xB0 << 15;
            lowerTurnChance((s32)(motion + 0x70), 0xFA << 2);
        } else {
            step = 0xF0 << 14;
            raiseTurnChance((s32)(motion + 0x70), 0xFA << 2);
        }
        if (signOf(*(s32 *)(motion + 0x08)) < 0) {
            s32 newX = gMainWorkspace.referenceX - step;
            s32 limit;
            *(s32 *)(motion + 0x08) = newX;
            limit = *(s32 *)(control + 0x00) + (s32)0xFF000000;
            if (newX < limit) {
                *(s32 *)(motion + 0x08) = gMainWorkspace.referenceX + step;
            }
        } else {
            s32 newX = gMainWorkspace.referenceX + step;
            s32 limit;
            *(s32 *)(motion + 0x08) = newX;
            limit = *(s32 *)(control + 0x00) + 0x1000000;
            if (newX > limit) {
                *(s32 *)(motion + 0x08) = gMainWorkspace.referenceX - step;
            }
        }
        if (getSpriteFacingSign((s32)sprite) > 0)
            *(s32 *)(motion + 0x10) = 0xC0 << 11;
        else
            *(s32 *)(motion + 0x10) = 0xFFFA0000;
        clear = 0;
        *(u16 *)(control + 0x16) = 5;
        *(u8 *)(actor + (s32)*(s16 *)(actor + 0x22) * 2 + 0x19) = clear;
        {
            u32 *scriptCmds = &gScriptCmdCallbackTable;
            startScriptStep(actor + 0x18, actor + 0x22, *scriptCmds);
        }
    }
}
