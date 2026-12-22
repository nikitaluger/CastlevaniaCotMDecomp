void setObjectAnimation(s32, s32, s32, s32);
void advanceAnimScript(s32, s32, void *, s32);
void sub_080A01CC(s32, s32);
s32 sub_080A01D4(s32);
void invokeScriptStep(void *, void *, s32);

/* Enemy actor step: advance animation frame 7 and its wobble offset, then
 * interpret the script step byte: steps 8/0x5A set a target's status to 1/2;
 * a zero status resets the step to 0 and dispatches the script handler. */
/**
 * Per-frame enemy actor step: advances animation frame 7 and its wobble offset, then interprets the
 * current script step byte - steps 8 and 0x5A set the target's status to 1 or 2, and a cleared status
 * resets the step and dispatches the script handler.
 */
void updateEnemyScript(void *actor)
{
    u8 *self = (u8 *)actor;
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *workState = *(u8 **)(self + 0x3C);
    u8 *anim = workState + 0x34;
    u8 *state = workState + 0x48;

    setObjectAnimation(sprite, (s32)anim, 7, 1);
    advanceAnimScript(sprite, (s32)anim, workState, (s32)state);

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) > 7)
    {
        switch (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19))
        {
        case 8:
            sub_080A01CC(*(s32 *)(state + 0x1C), 1);
            break;
        case 0x5A:
            sub_080A01CC(*(s32 *)(state + 0x1C), 2);
            break;
        }

        {
            s32 targetStatus = sub_080A01D4(*(s32 *)(state + 0x1C));
            if (targetStatus == 0)
            {
                *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = targetStatus;
                {
                    s32 *handlerTable = (s32 *)0x08671BB0;
                    invokeScriptStep(self + 0x18, self + 0x22, *handlerTable);
                }
            }
        }
    }
}
