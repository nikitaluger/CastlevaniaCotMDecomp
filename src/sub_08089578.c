struct GameState {
    u8 _0[0x10];
    u32 scriptId;
    u32 state;
    u8 _1[4];
    u32 subState;
    u8 _2[0x1824];
    u32 flags;
};
extern struct GameState gMainWorkspace;

void invokeScriptStep(void *, void *, s32); /* advance the actor's bytecode stream */
void startEffectTimer(void *, s32, s32);    /* initialize a sub-script runner */
void stepDelayTimer(void *, void *);      /* step a sub-script runner */

/* Script command: once the global game state is 0x11, initialize the actor's
 * sub-script runner with handler table 0x0850644C, step it against the actor's
 * sprite, clear the current step byte and run the next command. */
void sub_08089578(void *arg0) {
    void *work = *(void **)((u8 *)arg0 + 0x6C);
    void *sprite = *(void **)((u8 *)arg0 + 0x38);
    if (gMainWorkspace.state == 0x11) {
        void *runner = (u8 *)work + 0x20;
        startEffectTimer(runner, 0, 0x0850644C);
        stepDelayTimer(runner, sprite);
        *(u8 *)((u8 *)arg0 + (*(s16 *)((u8 *)arg0 + 0x22)) * 2 + 0x19) = 0;
        {
            s32 *stream = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, *stream);
        }
    }
}
