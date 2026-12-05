#define SCRIPT_STEP_PLAY_SOUND_A 0x5A
#define SCRIPT_STEP_PLAY_SOUND_B 0x78
#define SCRIPT_SOUND_ID 0x170
#define SCRIPT_SOUND_PERIOD 0x0A

struct ScriptStep {
    u8 _0[0x17];
    u8 flag17;
    u8 mode18;
    u8 step;
};

struct ScriptControl {
    u8 _0[4];
    void *target;
    u8 _8[0x16 - 0x8];
    u8 mode;
    u8 _17[0x18 - 0x17];
    u32 mode18;
    u32 timer1C;
};

struct ScriptState {
    u8 _0[0x34];
    void *animState;
    u8 _38[0x48 - 0x38];
    struct ScriptControl *control;
    u8 _4C[0x60 - 0x4C];
    u8 stepCounter;
    u8 _61[3];
    u32 timer;
};

struct CompanionActor {
    u8 _0[0x22];
    s16 stepIndex;
    u8 _24[0x38 - 0x24];
    void *sprite;
    struct ScriptState *scriptState;
};

extern void *gMenuScriptCallback;

extern void setObjectAnimation(void *, void *, s32, s32);
extern void advanceAnimTrack(void *, void *);
extern void playTimedSoundEffect(s32, void *, s32, void *);
extern void activateControl(void *);
extern void deactivateControl(void *);
extern void _call_via_r3(void *, void *, s32, void *);

/* Advance the companion sprite's animation, then handle the script step's
 * timed events: sounds at steps 0x5A and 0x78, and script redirection
 * through the menu script callback. */
void updateCompanionScript(struct CompanionActor *actor) {
    void *sprite = actor->sprite;
    struct ScriptState *scriptState = actor->scriptState;
    void *animState = (u8 *)scriptState + 0x34;
    struct ScriptControl *control = (struct ScriptControl *)((u8 *)scriptState + 0x48);
    u8 controlMode;
    u8 controlMode2;

    setObjectAnimation(sprite, animState, 0, 1);
    advanceAnimTrack(sprite, animState);

    if (((struct ScriptStep *)((u8 *)actor + actor->stepIndex * 2))->step > SCRIPT_STEP_PLAY_SOUND_A) {
        playTimedSoundEffect(SCRIPT_SOUND_ID, (u8 *)scriptState + 0x60, SCRIPT_SOUND_PERIOD, (u8 *)scriptState + 0x64);
    }
    if (((struct ScriptStep *)((u8 *)actor + actor->stepIndex * 2))->step == SCRIPT_STEP_PLAY_SOUND_A) {
        controlMode = control->mode;
        switch (controlMode) {
        case 0:
            control->timer1C = 7;
            control->mode18 = controlMode;
            playTimedSoundEffect(SCRIPT_SOUND_ID, (u8 *)scriptState + 0x60, SCRIPT_SOUND_PERIOD, (u8 *)scriptState + 0x64);
            activateControl(control->target);
            break;
        case 1:
            deactivateControl(control->target);
            break;
        }
    }
    if (((struct ScriptStep *)((u8 *)actor + actor->stepIndex * 2))->step == SCRIPT_STEP_PLAY_SOUND_B) {
        controlMode2 = control->mode;
        switch (controlMode2) {
        case 0:
            ((struct ScriptStep *)((u8 *)actor + actor->stepIndex * 2))->flag17 = controlMode2;
            {
                void **callbackSlot = &gMenuScriptCallback;
                _call_via_r3((u8 *)actor + 0x18, (u8 *)actor + 0x22, 2, *callbackSlot);
            }
            return;
        case 1:
            ((struct ScriptStep *)((u8 *)actor + actor->stepIndex * 2))->flag17 = 0;
            {
                void **callbackSlot = &gMenuScriptCallback;
                _call_via_r3((u8 *)actor + 0x18, (u8 *)actor + 0x22, 1, *callbackSlot);
            }
            break;
        }
    }
}
