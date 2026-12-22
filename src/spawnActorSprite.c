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
 * Spawns the entity's sprite: allocates its work slot and the visual object (releasing the slot and
 * aborting the script if that fails), then clears the step byte, runs the script interpreter, advances
 * the step byte and dispatches the handler for the new step.
 */
void spawnActorSprite(void *actor)
{
    s32 sprite;
    s16 slotIndex;
    u8 *stepPtr;
    s32 *callbackTable;

    if (allocWorkSlot(actor, 0, 0x44, 3) == 0) {
        sub_080C31E0(actor, *(s32 *)((u8 *)actor + 0x24));
        return;
    }

    sprite = allocSpriteObject();
    if (sprite == 0) {
        cleanupFailedEffectSpawn(actor);
        return;
    }

    *(s32 *)((u8 *)actor + 0x38) = sprite;

    slotIndex = *(s16 *)((u8 *)actor + 0x22);
    *(u8 *)((u8 *)actor + slotIndex * 2 + 0x19) = 0;

    callbackTable = (s32 *)0x08671BB0;
    stepPtr = (u8 *)actor + 0x18;
    invokeScriptStep(stepPtr, (u8 *)actor + 0x22, *callbackTable);

    slotIndex = *(s16 *)((u8 *)actor + 0x22);
    *(u8 *)((u8 *)actor + slotIndex * 2 + 0x19) += 1;

    slotIndex = *(s16 *)((u8 *)actor + 0x22);
    stepPtr += slotIndex * 2;
    {
        u8 step = *stepPtr;
        s32 *handlers = *(s32 **)((u8 *)actor + 0x14);
        sub_080C31E0(actor, handlers[step]);
    }
}
