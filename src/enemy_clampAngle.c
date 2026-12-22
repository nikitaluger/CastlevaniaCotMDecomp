extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;

struct S {
    s16 angle;
    u16 flags;
    u16 counter;
};

/**
 * Clamps an enemy's angle to [-0x4000, +0x4000]. When the angle is clamped,
 * resets the angle state's flags and counter, clears a flag byte on the
 * enemy, and runs the next script command through the callback table.
 */
void enemy_clampAngle(void *self)
{
    struct S *angleState;
    s16 angle;

    angleState = (struct S *)((u8 *)*(void **)((u8 *)self + 0x3C) + 0x48);
    angle = angleState->angle;

    if (angle > 0x3FFF) {
        angleState->angle = (s16)0x4000;
        angleState->flags = (u16)0;
        angleState->counter = 0x14;
        *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = (u8)0;
        {
            s32 *p = &gScriptCallbackTable;
            invokeScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *p);
        }
    }
    else if (angle <= -0x4000) {
        angleState->angle = (s16)(-0x4000);
        angleState->flags = (u16)0;
        angleState->counter = 0x14;
        *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = (u8)0;
        {
            s32 *p = &gScriptCallbackTable;
            invokeScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *p);
        }
    }
}
