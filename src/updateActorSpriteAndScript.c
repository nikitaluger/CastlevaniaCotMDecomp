extern void stepDelayTimer(s32, s32);
extern void startEffectTimer(s32, s32, s32);
extern void sub_0806D588(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];
extern u8 gMainWorkspace[];

struct F02 { u8 pad[2]; u16 f02; };
static inline s32 zero32(void) { return 0; }

/* Updates this object's sprite: in mode 1 it (re)initializes the sprite
 * animation from the table at 0x084FEBF8, sets the actor's 0x10 flag, resets
 * the script step and runs the script handler; then it advances the sprite
 * timer and refreshes the actor's position from the global room data. */
/**
 * Updates an actor's sprite from its work state. When the global game mode is 1 it restarts the sprite
 * animation from the table at 0x084FEBF8, raises the actor's 0x10 flag, resets the script step and
 * dispatches the current script handler; it then advances the sprite delay timer and refreshes the
 * actor's screen position.
 */
void updateActorSpriteAndScript(void *entity) {
    s32 unused;
    u8 *entityBytes = (u8 *)entity;
    u8 *work = *(u8 **)(entityBytes + 0x6C);
    u8 *spritePart = work + 4;
    s32 spriteObject = *(s32 *)(entityBytes + 0x38);
    u8 *mainWorkspace = gMainWorkspace;
    s32 gameMode = *(s32 *)(mainWorkspace + 0x1C);
    s32 *scriptTable;
    if (gameMode == 1) {
        startEffectTimer((s32)(work + 0x20), 0, (s32)0x084FEBF8);
        {
            struct F02 *entityFlags = (struct F02 *)spriteObject;
            s32 zeroFlag;
            entityFlags->f02 |= 0x10;
            zeroFlag = zero32();
            *(s32 *)(spritePart + 8) = 0xFFFF0000;
            *(s32 *)(spritePart + 0x14) = gameMode;
            *(u8 *)(entityBytes + *(s16 *)(entityBytes + 0x22) * 2 + 0x19) = zeroFlag;
            scriptTable = (s32 *)0x08671BB0;
        }
        invokeScriptStep(entityBytes + 0x18, entityBytes + 0x22, *scriptTable);
    }
    stepDelayTimer((s32)(work + 0x20), spriteObject);
    sub_0806D588(spriteObject, (s32)spritePart);
}
