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
 * Spawns the entity's sprite and runs its script step. Allocates the entity's work slot and sprite
 * object, aborting through the pending callback (or spawn cleanup) if either fails; then clears the
 * current step's counter, invokes the script interpreter, advances the counter and dispatches the
 * handler for the new step.
 */
void spawnEntitySpriteAndRunStep(void *entity)
{
    s32 spriteObject;
    s16 stepIndex;
    u8 *stepRecord;
    s32 *callbackTable;

    if (allocWorkSlot(entity, 0, 0x68, 3) == 0) {
        sub_080C31E0(entity, *(s32 *)((u8 *)entity + 0x24));
        return;
    }

    spriteObject = allocSpriteObject();
    if (spriteObject == 0) {
        cleanupFailedEffectSpawn(entity);
        return;
    }

    *(s32 *)((u8 *)entity + 0x38) = spriteObject;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    *(u8 *)((u8 *)entity + stepIndex * 2 + 0x19) = 0;

    callbackTable = (s32 *)0x08671BB0;
    stepRecord = (u8 *)entity + 0x18;
    invokeScriptStep(stepRecord, (u8 *)entity + 0x22, *callbackTable);

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    *(u8 *)((u8 *)entity + stepIndex * 2 + 0x19) += 1;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    stepRecord += stepIndex * 2;
    {
        u8 handlerIndex = *stepRecord;
        s32 *handlerTable = *(s32 **)((u8 *)entity + 0x14);
        sub_080C31E0(entity, handlerTable[handlerIndex]);
    }
}
