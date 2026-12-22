extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u32 gScriptCallbackTable[];

/* Fill the work state's four-slot coordinate arrays (+0x48..+0x54 and
 * +0x58..+0x64) with the actor's x/y from +0x4C/+0x5C, then clear this
 * actor's script-action byte and advance the script. */
/**
 * Runs one step of a scripted actor's script: copies the actor's X/Y into four coordinate slots of its
 * work state, invokes the step callback from the main-object timer table, then dispatches the handler
 * selected by the current script opcode.
 */
void dispatchActorScriptStep(void *entity) {
    u8 *actor = (u8 *)entity;
    u32 work = *(u32 *)(actor + 0x3C);
    u32 slot = 0;
    const u32 *callbackTable = gScriptCallbackTable;
    u32 *coordSlot;
    u8 *stepEntry;
    coordSlot = (u32 *)(work + 0x48);
    for (; slot <= 3; slot++) {
        *coordSlot = *(u32 *)(actor + 0x4C);
        *(u32 *)((u8 *)coordSlot + 0x10) = *(u32 *)(actor + 0x5C);
        coordSlot++;
    }
    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
    stepEntry = actor + 0x18;
    invokeScriptStep(stepEntry, actor + 0x22, *callbackTable);
    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) += 1;
    stepEntry = stepEntry + (*(s16 *)(actor + 0x22)) * 2;
    sub_080C31E0(actor, *(u32 *)((u8 *)*(u32 *)(actor + 0x14) + *(u8 *)stepEntry * 4));
}
