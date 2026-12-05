extern void sub_080C31E0(void *, void *);
extern void sub_080C31E8(void *, void *, s32, void *);
extern s32 updateObjectDisplayState(s32, void *);

/* Check scripted entity bounds: dispatch cleanup when out of range, otherwise run the script step and copy state to the paired entity. */ void handleScriptedEntityBounds(u8 *object) {
    s32 sprite = *(s32 *)(object + 0x38);
    u8 *state = *(u8 **)(object + 0x3C);
    u8 *other = *(u8 **)(object + 0x4C);

    if (*(u32 *)(state + 8) + 0x001FFFFF > 0x023FFFFE) goto do_calls;
    if (*(s32 *)(state + 0xc) <= (s32)0xFFE00000) goto do_calls;
    if (*(s32 *)(state + 0xc) <= 0x021FFFFF) goto main_logic;
do_calls:
    sub_080C31E0(other, *(void **)(other + 0x24));
    sub_080C31E0(object, *(void **)(object + 0x24));
    return;
main_logic:
    if (*(u8 *)(object + 0x9c) != 0) {
        u8 *slot = (u8 *)((u32)(*(s16 *)(object + 0x22)) * 2 + (u32)object);
        u8 zero = 0;
        *(u8 *)(slot + 0x1b) = zero;
        { void **cb = (void **)0x08671BDC;
          sub_080C31E8(object + 0x18, object + 0x22, 2, *cb); }
    }
    if (updateObjectDisplayState(sprite, state) == 0) {
        *(u32 *)(object + 0x14) = (u32)0x0866FDB4;
        *(u16 *)(object + 0x22) = *(u16 *)(object + 0x22) + 1;
        {
            u8 *slot = (u8 *)((u32)(*(s16 *)(object + 0x22)) * 2 + (u32)object);
            slot[0x19] = slot[0x19] + 1;
        }
        {
            s32 slotIndex = *(s16 *)(object + 0x22) * 2;
            u8 *slotBase = object + 0x18;
            u8 cmd = *(slotBase + slotIndex);
            void **table = *(void **)(object + 0x14);
            sub_080C31E0(object, table[cmd]);
        }
        *(u16 *)(object + 0x22) = *(u16 *)(object + 0x22) - 1;
    }
    *(u32 *)(other + 0x4c) = *(u32 *)(state + 8);
    *(u32 *)(other + 0x5c) = *(u32 *)(state + 0xc);
    *(u32 *)(other + 0x7c) = *(u32 *)(object + 0x7c);
    *(u32 *)(other + 0x8c) = *(u32 *)(object + 0x8c);
}
