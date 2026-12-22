extern s32 gMenuState;
extern u8 D_0083FC00;
extern s32 sub_08005F1C(u16 id);
extern void stopAllSounds(void);
extern void sub_080C08D0(s32 mode);
extern void invokeScriptStep(void *state, void *step, s32 data);
extern void sub_080C31E0(void *actor, s32 handler);

/* Handles the multi-part sprite's script step: in the pause menu (gMenuState==2)
 * it stops sounds and (re)starts the script; otherwise it advances to the next
 * script step when the status check passes. */
void updateScriptedMultiPartStep(u8 *actor) {
    if (gMenuState == 2) {
        u8 *stepPtr = (u8 *)((u32)(*(s16 *)(actor + 0x22) * 2) + (u32)actor);
        if (stepPtr[0x19] == 0x68) {
            stopAllSounds();
            sub_080C08D0((u32)&D_0083FC00 & 0xF0000);
            *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
            {
                s32 *scriptTable = (s32 *)0x08671BB0;
                invokeScriptStep(actor + 0x18, actor + 0x22, *scriptTable);
            }
        }
        return;
    }
    {
        s32 status = sub_08005F1C(0x151);
        if (status == 0) {
            *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = status;
            {
                s32 *scriptTable = (s32 *)0x08671BB0;
                u8 *actionList = actor + 0x18;
                invokeScriptStep(actionList, actor + 0x22, *scriptTable);
                *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) =
                    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) + 1;
                {
                    s32 actionOffset = (*(s16 *)(actor + 0x22)) * 2;
                    u8 actionId = *(actionList + actionOffset);
                    u8 **stepHandlers = *(u8 **)(actor + 0x14);
                    sub_080C31E0(actor, (s32)stepHandlers[actionId]);
                }
            }
        }
    }
}
