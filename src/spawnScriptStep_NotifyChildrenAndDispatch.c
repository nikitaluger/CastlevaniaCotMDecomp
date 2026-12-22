extern void sub_08005E80(s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Spawn-step script callback: invoke the callback stored in each of the three
 * child objects, play sound 0x17C, then reset the script step and dispatch the
 * script handler and the next handler from the entity's function table. */
/**
 * Spawn-step script callback: invokes the callback stored in each of the three child objects, plays
 * sound 0x17C, then resets the current script step and dispatches both the script handler and the next
 * handler from the entity's function table.
 */
void spawnScriptStep_NotifyChildrenAndDispatch(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *work = *(u8 **)(self + 0x3C);
    u32 childIndex = 0;
    u8 **childPtr = (u8 **)(work + 0x68);
    u8 *script;
    s32 *callbackTable;

    do {
        u8 *child = *childPtr++;
        sub_080C31E0(child, *(void **)(child + 0x24));
        childIndex++;
    } while (childIndex <= 2);
    sub_08005E80(0x17C);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    callbackTable = (s32 *)0x08671BB0;
    script = self + 0x18;
    invokeScriptStep(script, self + 0x22, *callbackTable);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    script += *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + *(u8 *)script * 4));
}
