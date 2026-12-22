void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

struct S_03000830 { u8 pad[8]; u16 counter; };
extern struct S_03000830 gCrossfadeGfxState;

/* Decrements a hardware counter by seven; once it runs out, clears a flag,
 * fires a callback, advances to the next entry and calls its function pointer. */
void sub_08002700(void *obj) {
    u8 *self = (u8 *)obj;
    u8 *entry;
    s32 *callbackEntry;
    u16 v;

    v = gCrossfadeGfxState.counter;
    if (v <= 7) {
        u8 clearValue;
        gCrossfadeGfxState.counter = 0;
        clearValue = 0;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = clearValue;
        callbackEntry = (s32 *)0x08671BB0;
        entry = self + 0x18;
        invokeScriptStep(entry, self + 0x22, *callbackEntry);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        entry += *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(obj, *(void **)((u8 *)*(u32 *)(self + 0x14) + *(u8 *)entry * 4));
    } else {
        gCrossfadeGfxState.counter = v - 7;
    }
}
