/* Spawn a fresh child actor for this script step after a capacity check: inherit
 * the parent's sprite flip bit and a global display value, clear the current
 * script slot, then dispatch the next command in the table. */
struct S_02025FF0 { u8 _[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;
s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void sub_080C31E0(void *, s32);
void invokeScriptStep(void *, void *, s32);
/* Spawn a fresh child actor for this script step after a capacity check: inherit the parent's sprite flip bit and a global display value, clear the current script slot, then dispatch the next command in the table. */ void spawnFreshChildActorForScriptStepAlt2(void *script) {
    void *childActor;
    u8 zeroVal;
    u16 spriteFlags;
    if (allocWorkSlot(script, 0, 0x68, 3) == 0) {
        sub_080C31E0(script, *(s32 *)((u8 *)script + 0x24));
        return;
    }
    childActor = allocSpriteObject();
    if (childActor == NULL) {
        cleanupFailedEffectSpawn(script);
        return;
    }
    *(void **)((u8 *)script + 0x38) = childActor;
    *(s32 *)((u8 *)childActor + 0x1C) = 0x80000004;
    spriteFlags = (u16)((*(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)script + 0x28) + 0x38) + 2) & 0x10) | *(u16 *)((u8 *)childActor + 2));
    zeroVal = 0;
    *(u16 *)((u8 *)childActor + 2) = spriteFlags;
    *(u16 *)childActor = gMainWorkspace.w;
    *(u8 *)((u8 *)script + (*(s16 *)((u8 *)script + 0x22)) * 2 + 0x19) = zeroVal;
    {
        s32 *paramPtr = (s32 *)0x08671BB0;
        invokeScriptStep(script + 0x18, script + 0x22, *paramPtr);
    }
    {
        u8 *slotPtr = (u8 *)((u32)(*(s16 *)((u8 *)script + 0x22)) * 2 + (u32)script);
        slotPtr[0x19] = (u8)(slotPtr[0x19] + 1);
    }
    {
        s32 cmdOffset = (*(s16 *)((u8 *)script + 0x22)) * 2;
        u8 *cmdArray = (u8 *)script + 0x18;
        u8 cmdIndex = *(cmdArray + cmdOffset);
        u8 **cmdTable = *(u8 **)((u8 *)script + 0x14);
        sub_080C31E0(script, (s32)cmdTable[cmdIndex]);
    }
}
