extern void sub_08005E80(s32);
extern void setObjectAnimation(s32, void *, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
struct S_02025FF0_174C { u8 _0[0x174C]; s32 v; };
extern struct S_02025FF0_174C gMainWorkspace;

/* Handles the state-10 transition: plays a sound, flags the entity, sets velocity/position, swaps to animation 0x26, resets the state, and starts the next script step. */ void onState10Trigger(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *gfx = *(u8 **)(self + 0x38);
    u8 *entity = *(u8 **)(self + 0x3C);
    u8 *anim = entity + 0x34;
    u8 stateId = *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19);
    s32 *cbTable;
    s32 x;
    if (stateId == 10) {
        sub_08005E80(0x164);
        { struct E { u8 pad[4]; u16 flags; }; ((struct E *)entity)->flags |= 4; }
        *(s32 *)(entity + 0x14) = (s32)0xFFFC0000;
        if (gMainWorkspace.v > (x = *(s32 *)(entity + 8)) - 0x400000 && gMainWorkspace.v < x + 0x400000) {
            *(s32 *)(entity + 0x10) = 0;
        } else {
            *(s32 *)(entity + 0x10) = (*(u16 *)(gfx + 2) & 0x10) ? 0x28000 : (s32)0xFFFD8000;
        }
        setObjectAnimation((s32)gfx, anim, 0x26, 0);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        cbTable = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *cbTable);
    }
}
