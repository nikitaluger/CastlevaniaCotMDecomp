s32 applyAreaEffectBehavior(void *, s32, void *);
s32 stepDelayTimer(s32, s32);
void advanceScriptStep(void *, void *);
void startEffectTimer(s32, s32, s32);
void setSpriteScreenPosition(s32, void *);
void spawnVariant2Effect(s32, s32, s32);
void _call_via_r1(void *, s32);
void startScriptStep(void *, void *, s32);

extern u8 gAreaEffectTimerData[];
extern s32 gScriptCmdCallbackTable;

struct S_02025FF0 {
    u8 pad0[0x14ED];
    u8 gameMode;
    u8 pad14EE[0x14F4 - 0x14EE];
    s32 field14F4;
    s32 field14F8;
    s32 field14FC;
    s32 field1500;
};
extern struct S_02025FF0 gMainWorkspace;

/* Area effect entity update: applies the current area action; on actions 2-3
 * advances the script step, on action 0 runs the step timer, spawns effects
 * and refreshes workspace fields. */
void updateAreaEffectEntity(u8 *entity)
{
    u8 *comp = *(u8 **)(entity + 0x6C);
    u8 *ctx = comp + 4;
    s32 stateObj = *(s32 *)(entity + 0x38);
    s32 action = applyAreaEffectBehavior(entity, stateObj, ctx);
    if ((u32)(action - 2) <= 1) {
        advanceScriptStep(entity, ctx);
    }
    if (action == 0) {
        u8 *timer = comp + 0x20;
        s32 result = stepDelayTimer((s32)timer, stateObj);
        if (result == 0) {
            startEffectTimer((s32)timer, 0, (s32)gAreaEffectTimerData);
            gMainWorkspace.field14F4 = gMainWorkspace.field14F8 << 6;
            gMainWorkspace.field14F8 = result;
            *(u8 *)(entity + (s32)*(s16 *)(entity + 0x22) * 2 + 0x19) = (u8)result;
            {
                s32 *hookSlot = &gScriptCmdCallbackTable;
                startScriptStep(entity + 0x18, entity + 0x22, *hookSlot);
            }
        }
        stepDelayTimer((s32)timer, stateObj);
        setSpriteScreenPosition(stateObj, ctx);
        gMainWorkspace.field14FC = *(s32 *)(comp + 4);
        gMainWorkspace.field1500 = *(s32 *)(ctx + 4);
        if (gMainWorkspace.gameMode != 0x8A) {
            spawnVariant2Effect(*(s32 *)(comp + 4), *(s32 *)(ctx + 4), 0);
            _call_via_r1(entity, *(s32 *)(entity + 0x24));
        }
    }
}
