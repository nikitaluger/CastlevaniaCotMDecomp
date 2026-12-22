struct S_02025FF0 { u8 _0x000[0x189C]; u32 v; };
extern struct S_02025FF0 gMainWorkspace;
extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern s32 signOf(s32);
extern void invokeScriptStep(void *, void *, s32);

/* Enemy idle check: when the player is in the same vertical cell band and
 * close enough on both axes, turn to face the player and run the next
 * script command. */
/**
 * Checks whether the player is in the same vertical band and within range, then faces the player and
 * advances to the next script command.
 */
void advanceScriptWhenPlayerNear(u8 *actor) {
    u8 *body = *(u8 **)(actor + 0x3C);
    u8 *actorState = body + 0x48;
    u32 focusBand = gMainWorkspace.v & 0x3F;
    s32 actorBand = *(s32 *)(body + 0x0C);
    s32 scriptFlag;
    s32 facingDir;
    if (actorBand < 0) actorBand += 0x1FFFF;
    actorBand = (actorBand >> 17) & 0x3F;
    if (focusBand == (u32)actorBand) {
        if (absXFromFocus(*(s32 *)(body + 0x08)) <= 0x700000) {
            if (absYFromFocus(*(s32 *)(body + 0x0C)) <= 0x600000) {
                facingDir = signOf(*(s32 *)(body + 0x08)) << 8;
                scriptFlag = 0;
                *(u16 *)(actorState + 0x02) = (u16)facingDir;
                actor[*(s16 *)(actor + 0x22) * 2 + 0x19] = scriptFlag;
                {
                    u32 *scriptTable = (u32 *)0x08671BB0;
                    invokeScriptStep(actor + 0x18, actor + 0x22, *scriptTable);
                }
            }
        }
    }
}
