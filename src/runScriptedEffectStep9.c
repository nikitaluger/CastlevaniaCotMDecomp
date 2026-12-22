struct ScriptStepState {
    u8 _0x00[0x14];
    u32 stepTable;
    u8 _0x18[0x0A];
    s16 stepIndex;
    u32 _0x24;
    u8 _0x28[0x10];
    u32 animController;
    u32 renderState;
};
extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void *gScriptStepCallbacks;

/**
 * One step of a scripted effect: advances the script step, plays animation
 * frame 9, dispatches the current step's callback from the effect's step
 * table, and when the render timer goes negative rewinds the step and runs
 * the script-end callback.
 */
void runScriptedEffectStep9(struct ScriptStepState *obj)
{
    void *animCtrl;
    u8 *body;
    u8 *stepBytes;
    void *animState;
    s32 stepOffset;

    animCtrl = (void *)obj->animController;
    body = (u8 *)obj->renderState;
    animState = body + 0x34;
    body += 0x48;
    setAnimationFrame(animCtrl, animState, 0x09, 1);
    obj->stepTable = 0x0866E758;
    obj->stepIndex += 1;
    ((u8 *)obj)[obj->stepIndex * 2 + 0x19]++;
    stepOffset = obj->stepIndex * 2;
    stepBytes = (u8 *)obj + 0x18;
    sub_080C31E0(obj, *(void **)(obj->stepTable + *(u8 *)(stepBytes + stepOffset) * 4));
    obj->stepIndex -= 1;
    if (*(s16 *)(body + 6) < 0) {
        ((u8 *)obj)[obj->stepIndex * 2 + 0x19] = 0;
        {
            void **endCallbacks = &gScriptStepCallbacks;
            sub_080C31E8(stepBytes, (u8 *)obj + 0x22, 2, *endCallbacks);
        }
    }
}
