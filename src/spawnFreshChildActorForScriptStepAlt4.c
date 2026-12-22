/* Spawn a child actor for this script step after a capacity check: inherit the
 * parent's sprite flip bit and a global display value, clear the current script
 * slot, then dispatch the next command in the table. */
struct S_02025FF0 { u8 _[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;
extern s32 allocWorkSlot(void *, s32, s32, s32);
extern void *allocSpriteObject(void);
extern void cleanupFailedEffectSpawn(void *);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Spawn a child actor for this script step after a capacity check: inherit the parent's sprite flip bit and a global display value, clear the current script slot, then dispatch the next command in the table. */ void spawnFreshChildActorForScriptStepAlt4(void *script) {
    u8 *self = (u8 *)script;
    u8 *childActor;
    u32 zeroVal;
    u16 spriteFlags;
    if (allocWorkSlot(script, 0, 0x68, 3) == 0) {
        sub_080C31E0(script, *(void **)(self + 0x24));
        return;
    }
    childActor = allocSpriteObject();
    if (childActor == 0) {
        cleanupFailedEffectSpawn(script);
        return;
    }
    *(u8 **)(self + 0x38) = childActor;
    *(s32 *)(childActor + 0x1C) = 0x80000006;
    spriteFlags = (0x10 & *(u16 *)(self + 0x9C)) | *(u16 *)(childActor + 2);
    zeroVal = 0;
    *(u16 *)(childActor + 2) = spriteFlags;
    *(u16 *)childActor = gMainWorkspace.w;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zeroVal;
    {
        s32 *paramPtr = (s32 *)0x08671BB0;
        u8 *scriptData = self + 0x18;
        invokeScriptStep(scriptData, self + 0x22, *paramPtr);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        scriptData = scriptData + *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(script, *(void **)(*(u32 *)(self + 0x14) + *(u8 *)scriptData * 4));
    }
}
