extern s32 updateObjectDisplayState(void *, void *);
extern void syncSpriteToWorldPosition(void *, void *);
extern void sub_080C31E4(void *, void *, u32);
extern void sub_080C31E0(s32, s32);

void sub_080BC478(u8 *self) {
    void *state = *(void **)(self + 0x3c);
    void *script = *(void **)(self + 0x38);
    u8 *statePtr;
    u8 stateByte;
    s32 stateIndex;
    s32 callback;
    u32 *callbackTable;

    if (*(u32 *)((u8 *)state + 8) + 0x001FFFFFU > 0x023FFFFEU) goto skip;
    if (*(s32 *)((u8 *)state + 0xc) <= (s32)0xFFE00000) goto skip;
    if (*(s32 *)((u8 *)state + 0xc) <= 0x021FFFFF) goto cont;
    goto skip;

cont:
    if (updateObjectDisplayState(*(void **)(self + 0x28), state) == 0) {
        *(u16 *)state = 1 | *(u16 *)state;
    }
    if (!(*(u16 *)state & 1)) goto cont2;
    *(u8 *)((u8 *)*(void **)((u8 *)state + 0x28) + 1) = 0;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    callbackTable = (u32 *)0x08671BB0;
    sub_080C31E4(self + 0x18, self + 0x22, *callbackTable);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    statePtr = self + 0x18 + *(s16 *)(self + 0x22) * 2;
    stateByte = *statePtr;
    callback = *(s32 *)((u32)(stateByte * 4) + *(u32 *)(self + 0x14));
    sub_080C31E0((s32)self, callback);
    goto tail;
skip:
    callback = *(s32 *)(self + 0x24);
cont2:
    syncSpriteToWorldPosition(self, script);
tail:
    *(s32 *)(self + 0x14) = 0x086706D0;
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    stateIndex = *(s16 *)(self + 0x22) * 2;
    statePtr = self + 0x18 + stateIndex;
    stateByte = *statePtr;
    sub_080C31E0((s32)self, *(s32 *)((u32)(stateByte * 4) + *(u32 *)(self + 0x14)));
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
}
