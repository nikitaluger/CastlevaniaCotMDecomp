extern s32 scaleByRandom(u8);
extern void sub_080C31E8(u8 *, u8 *, s32, s32);
extern s32 gMainWorkspace[];
extern u8 actorDirectionChoiceTable[];
extern u16 actorDirectionScriptTable[];
extern s32 gMenuScriptCallback[];
/**
 * Chooses the actor's next facing/animation frame: picks a random not-yet-used direction from a
 * per-mask table, overrides it with left or right when the actor's X and the reference X in
 * gMainWorkspace are on opposite sides, records the direction in the used-direction mask, clears the
 * pending script flag and dispatches that direction's script step through the command callback table.
 */
void chooseActorDirectionFrame(u8 *actor)
{
    u8 *motion = *(u8 **)(actor + 0x3C);
    u8 *steer = motion + 0x48;
    u8 *choiceTable = actorDirectionChoiceTable;
    u8 choiceCount;
    s32 choice;
    s32 tableIndex;
    choiceCount = choiceTable[steer[6] * 4];
    choice = scaleByRandom(choiceCount) + 1;
    tableIndex = choice + steer[6] * 4;
    steer[4] = choiceTable[tableIndex];
    if ((*(s32 *)(motion + 8) > 0x01000000 && gMainWorkspace[0x5D3] <= 0x002FFFFF) || (*(s32 *)(motion + 8) <= 0x00FFFFFF && gMainWorkspace[0x5D3] > 0x01D00000)) {
        steer[4] = 0;
    }
    if ((*(s32 *)(motion + 8) <= 0x00FFFFFF && gMainWorkspace[0x5D3] <= 0x002FFFFF) || (*(s32 *)(motion + 8) > 0x01000000 && gMainWorkspace[0x5D3] > 0x01D00000)) {
        steer[4] = 1;
    }
    { s32 t = (1 << steer[4]) | steer[6]; u8 z = 0; steer[6] = t; if ((u8)t == 7) steer[6] = z; *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x17) = z; }
    { s32 *gp = gMenuScriptCallback; sub_080C31E8(actor + 0x18, actor + 0x22, actorDirectionScriptTable[steer[4]], gp[0]); }
}
