extern void postDisplaySprite(s32, s32, s32, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, void *);
extern u8 D_080CAFA8[];
extern u32 D_0866CEF4[];
extern void *gScriptCmdCallbackTable;
struct RoomState { u8 _0[0x64]; u8 state, prevState, mirror; };
extern struct RoomState gMenuState;

/* Compare the room's current and previous state bytes; play one of two sounds
 * on a change, then refresh the cached bytes, dispatch the state's callback and
 * advance one script step. */
/* Compares the room's current and previous state bytes, plays a sound on change, refreshes cached bytes, dispatches the state's callback, and advances one script step. */ void updateMenuStateDisplay(u8 *entity) {
    u8 *stateTable = D_080CAFA8;
    u8 curIndex = gMenuState.state;
    u8 *curEntry = &stateTable[curIndex * 4];
    u8 prevIndex = gMenuState.prevState;
    u8 *prevEntry = &stateTable[prevIndex * 4];
    u8 curValue = *curEntry;
    u8 prevValue = *prevEntry;

    if (curValue != prevValue) {
        if (curValue == 0) {
            postDisplaySprite(1, (s32)0x08641588, (s32)0x050000A0, 0x60, 0x10);
        } else {
            postDisplaySprite(1, (s32)0x086415E8, (s32)0x050000A0, 0x60, 0x10);
        }
    }
    {
        u8 stateNow = gMenuState.state;
        gMenuState.mirror = stateNow;
        gMenuState.prevState = stateNow;
        sub_080C31E0(entity, (void *)D_0866CEF4[gMenuState.state]);
        {
            u8 zero = 0;
            s32 off = *(s16 *)(entity + 0x22);
            off <<= 1;
            off += (u32)entity;
            *(u8 *)(off + 0x19) = zero;
            {
                void **scriptCallbacks = &gScriptCmdCallbackTable;
                u8 *base = entity + 0x18;
                startScriptStep(base, entity + 0x22, *scriptCallbacks);
            }
            {
                s32 off2 = *(s16 *)(entity + 0x22);
                off2 <<= 1;
                off2 += (u32)entity;
                *(u8 *)(off2 + 0x19) = *(u8 *)(off2 + 0x19) + 1;
            }
            {
                s32 idx = (*(s16 *)(entity + 0x22)) * 2;
                u8 *base = entity + 0x18;
                u8 stepId = *(base + idx);
                void **callbacks = *(void **)(entity + 0x14);
                sub_080C31E0(entity, callbacks[stepId]);
            }
        }
    }
}
