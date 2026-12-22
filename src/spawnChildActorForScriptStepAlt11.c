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
/* Spawn a fresh child actor for this script step after a capacity check: inherit the parent's sprite flip bit and a global display value, clear the current script slot, then dispatch the next command in the table. */ void spawnChildActorForScriptStepAlt11(void *actor) {
    void *childActor;
    u8 zero;
    u16 spriteFlags;
    if (allocWorkSlot(actor, 0, 0x68, 3) == 0) {
        sub_080C31E0(actor, *(s32 *)((u8 *)actor + 0x24));
        return;
    }
    childActor = allocSpriteObject();
    if (childActor == NULL) {
        cleanupFailedEffectSpawn(actor);
        return;
    }
    *(void **)((u8 *)actor + 0x38) = childActor;
    *(s32 *)((u8 *)childActor + 0x1C) = 0x80000004;
    spriteFlags = (u16)((*(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)actor + 0x28) + 0x38) + 2) & 0x10) | *(u16 *)((u8 *)childActor + 2));
    zero = 0;
    *(u16 *)((u8 *)childActor + 2) = spriteFlags;
    *(u16 *)childActor = gMainWorkspace.w;
    *(u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2 + 0x19) = zero;
    {
        s32 *paramPtr = (s32 *)0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *paramPtr);
    }
    {
        u8 *slotPtr = (u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor);
        slotPtr[0x19] = (u8)(slotPtr[0x19] + 1);
    }
    {
        s32 cmdOffset = (*(s16 *)((u8 *)actor + 0x22)) * 2;
        u8 *cmdArray = (u8 *)actor + 0x18;
        u8 cmdIndex = *(cmdArray + cmdOffset);
        u8 **cmdTable = *(u8 **)((u8 *)actor + 0x14);
        sub_080C31E0(actor, (s32)cmdTable[cmdIndex]);
    }
}
