extern s32 scaleByRandom(s32);
extern s32 getAngleTurnDirection(s32, s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Pick a renewed facing angle from the actor's angle-range table that differs
 * from its last chosen angle, save it and its turn direction on the actor's
 * tracker, then run the actor's current script step. */
/* Pick a renewed facing angle from the actor's angle-range table that differs from its last chosen angle, save it and its turn direction on the actor's tracker, then run the actor's current script step. */ void pickRenewedFacingAngleAndRunScriptStep(void *actorEntity)
{
    u8 *entity = (u8 *)actorEntity;
    s32 newAngle;
    u8 *actorAi;
    u8 *angleIndexPtr;
    s32 *angleRangeTable;
    s32 *desiredAnglePtr;
    u32 actor;
    u8 *angleMinTable;

    actor = *(u32 *)(entity + 0x3C);
    actorAi = (u8 *)(actor + 0x48);
    angleRangeTable = (s32 *)0x081020C4;
    angleIndexPtr = entity;
    angleIndexPtr += 0x4C;
    angleMinTable = (u8 *)angleRangeTable + 4;
    desiredAnglePtr = (s32 *)(actor + 0x108);

    do {
        s32 angleDelta;
        angleDelta = *(s32 *)((u8 *)angleRangeTable + (*angleIndexPtr) * 8) - *(s32 *)(angleMinTable + (*angleIndexPtr) * 8);
        newAngle = scaleByRandom(angleDelta) + *(s32 *)(angleMinTable + (*angleIndexPtr) * 8);
    } while (newAngle == *(s32 *)(actorAi + 0xC0));

    {
        s32 turnRate;
        s32 stepOffset;
        u8 *stepBase;
        u8 stepId;
        s32 *scriptCallbackTable;

        turnRate = getAngleTurnDirection(*desiredAnglePtr, newAngle);
        *(s32 *)(actorAi + 0xC4) = newAngle;
        *(s32 *)(actorAi + 0xD0) = turnRate * 3;
        *(s32 *)(actorAi + 0xC8) = 0;
        *(u8 *)(actorAi + 0xD8) = 0;
        stepOffset = *(s16 *)(entity + 0x22) * 2;
        *(u8 *)((u32)stepOffset + (u32)entity + 0x19) = 0;
        scriptCallbackTable = (s32 *)0x08671BB0;
        stepBase = entity;
        stepBase += 0x18;
        invokeScriptStep(stepBase, entity + 0x22, *scriptCallbackTable);
        stepOffset = *(s16 *)(entity + 0x22) * 2;
        *(u8 *)((u32)stepOffset + (u32)entity + 0x19) = *(u8 *)((u32)stepOffset + (u32)entity + 0x19) + 1;
        stepOffset = *(s16 *)(entity + 0x22) * 2;
        stepBase += stepOffset;
        stepId = *stepBase;
        sub_080C31E0(entity, *(void **)(stepId * 4 + *(u32 *)(entity + 0x14)));
    }
}
