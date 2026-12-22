struct S_02025FF0 {
    u8 _0[0x1848];
    u32 field1848;
    u8 _1[0x18C5-0x184C];
    u8 field18C5;
    u8 field18C6;
};
extern struct S_02025FF0 gMainWorkspace;

extern u32 gScriptCallbackTable;
void sub_0805FBE4(void *arg0, u16 arg1);
void createActiveChildEffect(void *arg0, u16 arg1, u16 arg2);
void invokeScriptStep(void *arg0, void *arg1, u32 arg2);

// Marks global event flags (the field1848 bitmask plus two booleans), spawns a
// 0x14-byte child effect using the entity's stored parameters, clears the
// entity's per-slot byte, then calls the indirect effect callback.
/**
 * Marks global event flags, spawns a child effect for the entity (inactive or active depending on its
 * +0x5C field), clears the entity's per-slot script byte and advances its script callback.
 */
void spawnEntityEffect(void *entity) {
    gMainWorkspace.field1848 |= 0x4DFA0000;
    gMainWorkspace.field18C6 = 1;
    gMainWorkspace.field18C5 = 1;
    if (*(s16 *)((u8 *)entity + 0x5C) == 0) {
        sub_0805FBE4(entity, *(u16 *)((u8 *)entity + 0x4C));
    } else {
        createActiveChildEffect(entity, *(u16 *)((u8 *)entity + 0x4C), *(u16 *)((u8 *)entity + 0x54));
    }
    *(s8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) = 0;
    {
        void **scriptCallback = &gScriptCallbackTable;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *scriptCallback);
    }
}
