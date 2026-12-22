extern s32 allocWorkSlot(void *, s32, s32, s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];

/* Run the next script command for an entity: allocate its 0x10-byte script
 * work slot, invoke the sub-script callback, advance the step byte and
 * dispatch the resolved command handler. On allocation failure it just calls
 * the entity's pending handler at +0x24 and returns. */
void dispatchScriptCommandAlt(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *scriptStream;
    s32 *callbackTable;
    s32 handler;
    if (allocWorkSlot(entity, 0, 0x10, 3) == 0) {
        sub_080C31E0(entity, *(s32 *)(self + 0x24));
        return;
    }
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    callbackTable = (s32 *)gScriptCallbackTable;
    scriptStream = self + 0x18;
    invokeScriptStep(scriptStream, self + 0x22, *callbackTable);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    {
        u8 *commandPtr = scriptStream + *(s16 *)(self + 0x22) * 2;
        handler = *(u8 *)commandPtr;
        {
            s32 handlerTable = *(s32 *)(self + 0x14);
            handler = handler << 2;
            handler = handler + handlerTable;
        }
        sub_080C31E0(entity, *(s32 *)handler);
    }
}
