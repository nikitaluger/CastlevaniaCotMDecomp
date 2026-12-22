extern void stepDelayTimer(s32, s32);
extern void startEffectTimer(s32, s32, s32);
extern void sub_0806D588(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];
extern u8 gMainWorkspace[];

/* Updates this object's sprite: in mode 1 it (re)initializes the sprite
 * animation from the table at 0x084FEC40, flips the actor's 0x10 flag, resets
 * the script step and runs the script handler; then it advances the sprite
 * timer and refreshes the actor's position from the global room data. */
/**
 * Updates an actor's sprite: in mode 1 it reinitializes the animation from the table at 0x084FEC40,
 * flips the sprite's 0x10 flag, resets the script step and runs the script handler; then it advances
 * the sprite timer and refreshes the sprite position from the motion state.
 */
void updateActorSprite(void *actor) {
    s32 zero;
    u16 spriteFlags;
    u8 *actorBytes = (u8 *)actor;
    u8 *actorWork = *(u8 **)(actorBytes + 0x6C);
    u8 *motion = actorWork + 4;
    s32 spriteObj = *(s32 *)(actorBytes + 0x38);
    u8 *workspace = gMainWorkspace;
    s32 mode = *(s32 *)(workspace + 0x1C);
    s32 *scriptCallbacks;
    if (mode == 1) {
        startEffectTimer((s32)(actorWork + 0x20), 0, (s32)0x084FEC40);
        *(s32 *)(motion + 8) = -(*(s32 *)(motion + 8) * 2);
        spriteFlags = *(u16 *)(spriteObj + 2);
        spriteFlags ^= 0x10;
        zero = 0;
        *(u16 *)(spriteObj + 2) = spriteFlags;
        *(s32 *)(motion + 0x14) = mode;
        *(u8 *)(actorBytes + *(s16 *)(actorBytes + 0x22) * 2 + 0x19) = zero;
        scriptCallbacks = (s32 *)0x08671BB0;
        invokeScriptStep(actorBytes + 0x18, actorBytes + 0x22, *scriptCallbacks);
    }
    stepDelayTimer((s32)(actorWork + 0x20), spriteObj);
    sub_0806D588(spriteObj, (s32)motion);
}
