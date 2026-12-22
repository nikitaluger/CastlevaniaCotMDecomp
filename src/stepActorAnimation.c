s32 setGameStatusBit(u16);
s32 invokeScriptStep(void *, void *, s32);

/* Advance an actor's animation-driven state: bump a work value on the
 * animation's final frame, and when its flag 2 is set mark a resource bit and
 * dispatch the next bytecode script command. */
/**
 * Advances an actor's animation-driven state. On the last frame of animation 1 or 2 it bumps the
 * fixed-point value in the actor's work block by 0x20000; when the animation's flag bit 1 is set it
 * marks a resource status bit, clears the current script step byte and dispatches the next bytecode
 * script command.
 */
void stepActorAnimation(void *actor)
{
    void *animation;
    void *work;

    work = *(void **)((u8 *)actor + 0x3C);
    animation = work + 0x24;
    if ((*(u8 *)((u8 *)animation + 1) == 1) && (*(s32 *)((u8 *)animation + 4) == (*(u16 *)((u8 *)animation + 2) - 1))) {
        *(s32 *)((u8 *)work + 0x10) = *(s32 *)((u8 *)work + 0x10) + 0x20000;
    }
    if ((*(u8 *)((u8 *)animation + 1) == 2) && (*(s32 *)((u8 *)animation + 4) == (*(u16 *)((u8 *)animation + 2) - 1))) {
        *(s32 *)((u8 *)work + 0x10) = *(s32 *)((u8 *)work + 0x10) + 0x20000;
    }
    if (2 & *(u8 *)((u8 *)animation + 0)) {
        setGameStatusBit(**(u16 **)((u8 *)work + 0x20));
        *(s8 *)((u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2) + 0x19) = 0;
        {
            s32 *commandIdPtr = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *commandIdPtr);
        }
    }
}
