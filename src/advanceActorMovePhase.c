/**
 * Advance an actor's move phase while the global state at +0x14 is 6: restart the effect timer at
 * 0x0850643C and tick it once, reset the mover's speed and the global +0x1C, clear the script slot and
 * advance the actor's script. Finally push the mover's position to the sprite.
 */
void advanceActorMovePhase(void *actor) {
    u32 effectHandler = 0;
    s32 workBase;
    s32 sprite;
    void *mover;
    s32 *workspace;

    workBase = *(s32 *)((u8 *)actor + 0x6C);
    mover = (u8 *)workBase + 4;
    sprite = *(s32 *)((u8 *)actor + 0x38);
    workspace = (s32 *)0x02025FF0;
    if (workspace[5] == 6) {
        s32 effectTimer = workBase + 0x20;
        sub_08003A6C(effectTimer, effectHandler, 0x0850643C);
        sub_08003740(effectTimer, sprite);
        *(s32 *)((u8 *)mover + 0x2C) = 0x40;
        workspace[7] = 0x10;
        *(s8 *)((*(s16 *)((u8 *)actor + 0x22) * 2) + (u8 *)actor + 0x19) = 0;
        {
            s32 *callbackTable = (s32 *)0x08671BB0;
            sub_080C31E4((u8 *)actor + 0x18, (u8 *)actor + 0x22, *callbackTable);
        }
    }
    sub_0806D588(sprite, mover);
}
