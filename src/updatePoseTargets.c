extern s32 gTrigFuncTable;
extern s32 gPoseScriptCallbacks;

s32 _call_via_r1(s32, s32);
void invokeScriptStep(void *, void *, s32);

struct ScriptEntity {
    u8 _00[0x14];
    u32 callbacks;
    u8 _18[0x0A];
    s16 stepIndex;
    u8 _24[0x14];
    u8 *sprite;
    u8 *actor;
    u8 _40[0x0C];
    s32 flag;
    u8 _50[0x0C];
    s32 posX;
    u8 _60[0x0C];
    s32 posY;
    u8 _70[0x0C];
    s32 angle;
};

/* Spread sine/cosine offsets across the actor's tracked sprite slots, copy
 * the actor position and flipped angle, then run one pose script step. */
void updatePoseTargets(struct ScriptEntity *entity)
{
    u8 *sprite;
    u8 *actor;
    u32 *tracker;
    u32 *trigFunc;
    s32 cosVal;
    s32 sinVal;
    s32 sinOffset;
    s32 cosOffset;
    s32 sinStep;
    s32 cosStep;
    u32 i;
    u32 *slot, *clearSlot;

    sprite = entity->sprite;
    actor = entity->actor;
    tracker = (u32 *)(actor + 0x48);
    trigFunc = &gTrigFuncTable;
    cosVal = _call_via_r1(entity->angle + 0x4000, *trigFunc);
    sinVal = _call_via_r1(entity->angle, *trigFunc);

    i = 0;
    slot = tracker;
    sinOffset = sinVal << 2;
    cosOffset = cosVal << 2;
    sinStep = sinVal << 3;
    cosStep = cosVal << 3;
    for (; i <= 0x31; i++)
    {
        u8 *target = (u8 *)(*(volatile u32 *)slot);
        *(s16 *)(target + 0x0A) = (s16)(cosOffset >> 16);
        target = (u8 *)*slot++;
        *(s16 *)(target + 0x0C) = (s16)(sinOffset >> 16);
        sinOffset += sinStep;
        cosOffset += cosStep;
    }

    *(s32 *)(actor + 8) = entity->posX;
    *(s32 *)(actor + 0xC) = entity->posY;
    *(u16 *)(sprite + 8) = (u16)(0x4000 - entity->angle);

    if (entity->flag == 0)
    {
        s32 *scriptFunc;
        u8 *stepArgs;
        u8 *stepIndexPtr;
        u32 zero;

        i = 0;
        scriptFunc = &gPoseScriptCallbacks;
        stepArgs = (u8 *)entity + 0x18;
        stepIndexPtr = (u8 *)entity + 0x22;
        zero = 0;
        clearSlot = tracker;
        for (; i <= 0x31; i++)
        {
            ((u8 *)*clearSlot++)[1] = zero;
        }

        *(u8 *)((u8 *)entity + (s32)entity->stepIndex * 2 + 0x19) = 0;
        invokeScriptStep(stepArgs, stepIndexPtr, *scriptFunc);
        {
            s16 stepIndex = *(s16 *)((u8 *)entity + 0x22);
            u8 *stepCounter = (u8 *)((s32)stepIndex * 2 + (u32)entity);
            stepCounter[0x19]++;
        }
        {
            s16 stepIndex = *(s16 *)((u8 *)entity + 0x22);
            u8 *stepArg = stepArgs + (s32)stepIndex * 2;
            _call_via_r1((s32)entity, *(s32 *)(entity->callbacks + (u32)(*stepArg) * 4));
        }
    }
}
