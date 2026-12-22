extern void sub_080A860C(void *, void *);
extern void decelerateTargetX(void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gScriptStepCallbacks[];

/* Script-step callback: updates the control block shared with the companion,
 * then, when a trigger flag is set and its counter is zero, resets the current
 * script step and redirects the script to mode 3 or 8 depending on a flag. */
/**
 * Script-step callback that updates the control block shared with the companion and decelerates the
 * companion's target X. When the trigger counter is armed and reaches zero, it resets the current step
 * and redirects the script to mode 3 or 8 depending on the entity flag.
 */
void updateCompanionControl(void *entity)
{
    void *companion = *(void **)((u8 *)entity + 0x38);
    void *scriptState = *(void **)((u8 *)entity + 0x3C);
    void *control = (u8 *)scriptState + 0x48;

    sub_080A860C(entity, control);
    decelerateTargetX(companion, control);

    if (*(u8 *)((u8 *)scriptState + 0x120) != 0)
    {
        s32 triggerValue = *(s32 *)((u8 *)scriptState + 0x110);
        if (triggerValue == 0)
        {
            if (*(u8 *)((u8 *)entity + 0x4C) == 0)
            {
                s16 stepIndex = *(s16 *)((u8 *)entity + 0x22);
                *((u8 *)entity + stepIndex * 2 + 0x19) = 0;
                { u32 *pTable = gScriptStepCallbacks; sub_080C31E8((u8 *)entity + 0x18, (u8 *)entity + 0x22, 3, *pTable); }
            }
            else
            {
                s16 stepIndex = *(s16 *)((u8 *)entity + 0x22);
                *((u8 *)entity + stepIndex * 2 + 0x19) = 0;
                { u32 *pTable = gScriptStepCallbacks; sub_080C31E8((u8 *)entity + 0x18, (u8 *)entity + 0x22, 8, *pTable); }
            }
        }
    }
}
