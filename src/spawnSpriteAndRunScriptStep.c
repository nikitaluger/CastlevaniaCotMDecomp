extern s32 allocWorkSlot(void *, s32, s32, s32);
extern s32 allocSpriteObject(void);
extern void cleanupFailedEffectSpawn(void *);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Spawns the entity's sprite: allocates its work slot and the visual object
 * (releasing the slot and aborting the script if that fails), then clears the
 * step byte, runs the script interpreter, advances the step byte and
 * dispatches the handler for the new step. */
/**
 * Spawns the entity's sprite: allocates its work slot and visual object, bailing out through its
 * pending callback if either fails. Then runs the current script step, increments that step's
 * execution counter, and dispatches the handler for the step's command id.
 */
void spawnSpriteAndRunScriptStep(void *entity)
{
    s32 spriteObj;
    s16 stepIndex;
    u8 *stepEntry;
    s32 *scriptCallbacks;

    if (allocWorkSlot(entity, 0, 0x3C, 3) == 0) {
        sub_080C31E0(entity, *(s32 *)((u8 *)entity + 0x24));
        return;
    }

    spriteObj = allocSpriteObject();
    if (spriteObj == 0) {
        cleanupFailedEffectSpawn(entity);
        return;
    }

    *(s32 *)((u8 *)entity + 0x38) = spriteObj;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    *(u8 *)((u8 *)entity + stepIndex * 2 + 0x19) = 0;

    scriptCallbacks = (s32 *)0x08671BB0;
    stepEntry = (u8 *)entity + 0x18;
    invokeScriptStep(stepEntry, (u8 *)entity + 0x22, *scriptCallbacks);

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    *(u8 *)((u8 *)entity + stepIndex * 2 + 0x19) += 1;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    stepEntry += stepIndex * 2;
    {
        u8 commandId = *stepEntry;
        s32 *handlerTable = *(s32 **)((u8 *)entity + 0x14);
        sub_080C31E0(entity, handlerTable[commandId]);
    }
}
