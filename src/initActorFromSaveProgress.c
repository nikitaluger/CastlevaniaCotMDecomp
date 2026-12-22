extern void sub_08008D18(void *, s32);
extern s32 sub_08010440(void);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E4(void *, void *, void *);
extern void sub_080C31E8(void *, void *, s32, void *);

/**
 * On first run, checks save progress and stores the result; if no new progress
 * bit was set it takes one script path, otherwise spawns a child object and
 * takes the other, then advances to the next script action.
 */
void initActorFromSaveProgress(u8 *actor)
{
    s32 initialized = *(s32 *)(actor + 0x30);
    if (initialized == 0)
    {
        s32 progressBit = sub_08010440();
        *(s32 *)(actor + 0x3C) = progressBit;
        if (progressBit == 0)
        {
            s32 *callbacks;
            u8 *scriptState;
            *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
            callbacks = (s32 *)0x08671BD0;
            scriptState = actor + 0x18;
            sub_080C31E8(scriptState, actor + 0x22, 3, (void *)*callbacks);
            *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
            scriptState = scriptState + *(s16 *)(actor + 0x22) * 2;
            sub_080C31E0(actor, *(void **)(*(u32 *)(actor + 0x14) + *scriptState * 4));
        }
        else
        {
            s32 *callbacks;
            u8 *scriptState;
            sub_08008D18(actor, progressBit);
            *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
            callbacks = (s32 *)0x08671BB0;
            scriptState = actor + 0x18;
            sub_080C31E4(scriptState, actor + 0x22, (void *)*callbacks);
            *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
            scriptState = scriptState + *(s16 *)(actor + 0x22) * 2;
            sub_080C31E0(actor, *(void **)(*(u32 *)(actor + 0x14) + *scriptState * 4));
        }
    }
}
