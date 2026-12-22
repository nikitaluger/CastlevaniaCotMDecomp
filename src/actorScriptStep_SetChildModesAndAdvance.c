void setEntityModeIfPresent(s32, s32);
void invokeScriptStep(void *, void *, s32);

/*
 * When this actor's mode is above 1, sets six attached child objects to mode 2,
 * clears three motion flags, clears the current script step byte, and advances
 * the script.
 */
void actorScriptStep_SetChildModesAndAdvance(void *arg0)
{
    u8 *self = (u8 *)arg0;
    u8 *motion = *(u8 **)(self + 0x3C);
    u8 *children = motion + 0x48;

    if (*(u8 *)(self + 0x6C) > 1)
    {
        u32 i;
        u8 *flag94;
        u8 *flag95;
        u8 *flag96;
        void *scriptBase;
        void *scriptIdx;
        s32 *child;

        i = 0;
        flag94 = motion + 0x94;
        flag96 = motion + 0x96;
        flag95 = motion + 0x95;
        scriptBase = self + 0x18;
        scriptIdx = self + 0x22;
        child = (s32 *)children;

        do
        {
            setEntityModeIfPresent(*child++, 2);
            i++;
        } while (i <= 5);

        *flag94 = 0;
        *flag96 = 0;
        *flag95 = 0;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        invokeScriptStep(scriptBase, scriptIdx, *(s32 *)0x08671BB0);
    }
}
