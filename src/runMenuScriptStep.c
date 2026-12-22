extern void *allocSpriteObject(void);
extern void _call_via_r1(u8 *, void *);
extern void _call_via_r3(u8 *, u8 *, s32, u32);
extern u32 gScriptStepCallbacks;

/**
 * Ensures the script-driven menu object has its sprite, then runs the step
 * selected by entity->0x3C: it clears the step's command byte, dispatches the
 * step callback with the step id, advances the command byte and invokes the
 * resulting command handler. If the sprite allocation fails it calls the
 * object's fallback handler instead.
 */
void runMenuScriptStep(u8 *entity)
{
    u8 *sprite;
    void *callback;
    s32 zero;

    sprite = allocSpriteObject();
    if (sprite == NULL) {
        callback = *(void **)(entity + 0x24);
        _call_via_r1(entity, callback);
        return;
    }
    *(u8 **)(entity + 0x38) = sprite;
    *(u8 *)(entity + 0x40) = (zero = 0);
    *(u8 *)(sprite + 0x2a) &= 0xbf;
    *(u32 *)(sprite + 0x14) = zero;
    *(u32 *)(sprite + 0x18) = zero;

    switch (*(s8 *)(entity + 0x3c)) {
    case 0: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 1, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 1: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 2, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 2: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 3, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 3: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 4, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 4: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 5, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 5: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 6, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 6: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 7, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 7: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 8, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    case 8: {
        s16 stepIndex;
        u8 *cmdPtr;
        u32 *callbackPtr;
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) = 0;
        callbackPtr = &gScriptStepCallbacks;
        cmdPtr = entity + 0x18;
        _call_via_r3(cmdPtr, entity + 0x22, 9, *callbackPtr);
        stepIndex = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(entity + 0x22);
        cmdPtr += stepIndex * 2;
        callback = ((void **)*(u32 *)(entity + 0x14))[*(u8 *)cmdPtr];
        _call_via_r1(entity, callback);
        return;
    }
    default:
        return;
    }
}
