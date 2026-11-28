/* Zone-triggered AI step: when the player is inside the object's activation
 * zone pick the "enter" animation, otherwise pick the "idle" one and derive a
 * halfword animation offset from the object's X parameter. In both branches the
 * step's phase counter is reset, the action is begun and the step's callback
 * is dispatched. */
extern s32 isPlayerInEntityZone(void *);        /* player inside the object's zone? */
extern void setObjectAnimationFrame(u32, u32, s32, s32); /* start an animation */
extern void sub_080C31E0(void *, s32);          /* indirect call via r1 */
extern void sub_080C31E8(void *, void *, s32, s32); /* indirect call via r3 */
extern s16 gProximityAiAnimTable[];             /* animation entries */
extern u32 gScriptStepCallbacks;                /* script-step action value */
void updateProximityAiStep(struct ProximityAiObject *obj)
{
    u32 animChannel;
    struct ProximityAiParams *params;
    u32 animInfo;
    s32 inZone;
    animChannel = obj->animChannel;
    params = (struct ProximityAiParams *)obj->params;
    animInfo = 0x1C + (u32)params;
    inZone = isPlayerInEntityZone(obj);
    if (inZone == 1) {
        u8 *stepData; u8 *cursor; u8 step; u32 callback; u32 *cmdTable;
        setObjectAnimationFrame(animChannel, animInfo, gProximityAiAnimTable[params->animKind * 2], 0);
        *(u8 *)(params->stateBytes + 1) = 0;
        params->result = (u16)inZone;
        ((struct ProximityAiStepPhase *)((u8 *)obj + obj->stepIndex * 2))->phase = 0;
        cmdTable = &gScriptStepCallbacks;
        stepData = (u8 *)obj + 0x18;
        sub_080C31E8(stepData, (u8 *)obj + 0x22, 3, *cmdTable);
        ((struct ProximityAiStepPhase *)((u8 *)obj + obj->stepIndex * 2))->phase++;
        cursor = stepData + obj->stepIndex * 2;
        step = *cursor;
        callback = *(u32 *)((u8 *)obj->stepCallbacks + step * 4);
        sub_080C31E0(obj, callback);
    } else {
        u8 *stepData; u8 *cursor; u8 step; u32 callback; u32 *cmdTable;
        s16 stepIndex;
        s16 *actionTable;
        s32 offsetVal;
        u32 zero;
        u32 tableOff;
        u8 *stateBytes;
        stateBytes = (u8 *)params->stateBytes;
        offsetVal = *(s32 *)((u8 *)params + 0x10);
        if (offsetVal < 0) offsetVal += 0xFFFF;
        offsetVal = (offsetVal >> 16) - 0x1F;
        zero = 0;
        *(s16 *)(stateBytes + 6) = offsetVal;
        actionTable = gProximityAiAnimTable;
        tableOff = params->animKind * 4;
        actionTable += 1;
        setObjectAnimationFrame(animChannel, animInfo, *(s16 *)((u8 *)actionTable + tableOff), 0);
        stepIndex = obj->stepIndex;
        ((struct ProximityAiStepPhase *)((u8 *)obj + stepIndex * 2))->phase = zero;
        cmdTable = &gScriptStepCallbacks;
        stepData = (u8 *)obj + 0x18;
        sub_080C31E8(stepData, (u8 *)obj + 0x22, 1, *cmdTable);
        ((struct ProximityAiStepPhase *)((u8 *)obj + obj->stepIndex * 2))->phase++;
        cursor = stepData + obj->stepIndex * 2;
        step = *cursor;
        callback = *(u32 *)((u8 *)obj->stepCallbacks + step * 4);
        sub_080C31E0(obj, callback);
    }
}
