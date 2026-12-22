extern s32 allocWorkSlot(void *, s32, s32, s32);
extern s32 allocSpriteObject(void);
extern void cleanupFailedEffectSpawn(void *);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Same as spawnEntitySpriteAndRunStep: spawns the entity's visual object (aborting the script
 * and releasing the work slot if allocation fails), clears the current step
 * byte, runs the script interpreter, advances the step byte, then dispatches
 * the handler for the new step. */
/**
 * Spawns the actor's sprite: allocates its work slot and sprite object, bailing out through the
 * actor's pending callback if either fails. Then runs the actor's current script step, bumps that
 * step's execution counter, and dispatches the handler for the step's command id.
 */
void spawnActorSpriteAndInterpret(void *actor)
{
    s32 spriteObj;
    s16 stepIndex;
    u8 *stepEntry;
    s32 *scriptCallbacks;

    if (allocWorkSlot(actor, 0, 0x68, 3) == 0) {
        sub_080C31E0(actor, *(s32 *)((u8 *)actor + 0x24));
        return;
    }

    spriteObj = allocSpriteObject();
    if (spriteObj == 0) {
        cleanupFailedEffectSpawn(actor);
        return;
    }

    *(s32 *)((u8 *)actor + 0x38) = spriteObj;

    stepIndex = *(s16 *)((u8 *)actor + 0x22);
    *(u8 *)((u8 *)actor + stepIndex * 2 + 0x19) = 0;

    scriptCallbacks = (s32 *)0x08671BB0;
    stepEntry = (u8 *)actor + 0x18;
    invokeScriptStep(stepEntry, (u8 *)actor + 0x22, *scriptCallbacks);

    stepIndex = *(s16 *)((u8 *)actor + 0x22);
    *(u8 *)((u8 *)actor + stepIndex * 2 + 0x19) += 1;

    stepIndex = *(s16 *)((u8 *)actor + 0x22);
    stepEntry += stepIndex * 2;
    {
        u8 commandId = *stepEntry;
        s32 *handlerTable = *(s32 **)((u8 *)actor + 0x14);
        sub_080C31E0(actor, handlerTable[commandId]);
    }
}
