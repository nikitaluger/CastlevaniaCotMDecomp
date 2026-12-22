extern u32 D_081020D4[];
extern u32 gScriptCallbackTable;

/* Script-step callback: update the control block shared with the companion,
 * then, when a trigger flag is set and its counter is zero, load a mode value
 * from the D_081020D4 table into the script state, reset the current script
 * step and dispatch the script handler. */
/**
 * Script-step callback for a steering actor: updates the shared steering control block and decelerates
 * its horizontal velocity, then, once the trigger flag is set and the angular velocity has reached
 * zero, loads the mode-dependent turn value into the script state, clears the current step and
 * dispatches the script handler.
 */
void updateSteeringMotionScriptStep(void *entity) {
    u32 sprite;
    void *scriptState;
    s32 control;
    s32 angularVelocity;
    s32 *callbackTable;

    sprite = *((u32 *)((u8 *)entity + 0x38));
    scriptState = *((void **)((u8 *)entity + 0x3C));
    control = (s32)scriptState + 0x48;
    sub_080A860C(entity, control);
    decelerateTargetX(sprite, control);
    if (*((u8 *)((u8 *)scriptState + 0x120)) != 0) {
        angularVelocity = *((s32 *)((u8 *)scriptState + 0x110));
        if (angularVelocity == 0) {
            *((u32 *)((u8 *)scriptState + 0x130)) = D_081020D4[*((u8 *)((u8 *)entity + 0x4C))];
            *((s8 *)((u8 *)entity + *((s16 *)((u8 *)entity + 0x22)) * 2 + 0x19)) = (s8)angularVelocity;
            callbackTable = &gScriptCallbackTable;
            invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *callbackTable);
        }
    }
}
