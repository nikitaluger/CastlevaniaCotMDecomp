extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

struct WorkByte { u8 pad[0x138]; u8 f138; };
struct WorkWord0 { u8 pad[0x13C]; u32 f13C; };
struct WorkWord1 { u8 pad[0x140]; u32 f140; };

/* Actor step: clear three fields of the actor's work state, then reset the
 * current script slot, dispatch the script handler through the gScriptCallbackTable
 * table, and tail-call the next handler from the actor's function table. */
/**
 * Actor script step: clears three fields of the actor's work state, resets the current script slot,
 * invokes the script callback through gScriptCallbackTable, then dispatches the handler selected by
 * the next script byte from the actor's function table.
 */
void actorScriptStep_ResetWorkAndDispatch(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *script;
    s32 *callbackTable;

    ((struct WorkByte *)work)->f138 = 0;
    ((struct WorkWord0 *)work)->f13C = 0;
    ((struct WorkWord1 *)work)->f140 = 0x0C;

    {
        u8 zero = 0;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
    }
    callbackTable = (s32 *)0x08671BB0;
    script = self + 0x18;
    invokeScriptStep(script, self + 0x22, *callbackTable);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    script = script + *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + *(u8 *)script * 4));
}
