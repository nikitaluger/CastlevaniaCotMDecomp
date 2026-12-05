/* Render layer installed on the status-display object (see header layout). */
struct StatusDisplayLayer {
    u8 mode;         /* 0x00 */
    u8 kind;         /* 0x01 */
    u8 layer;        /* 0x02 */
    u8 priority;     /* 0x03 */
    u16 gfxIndex;    /* 0x04 */
    u16 anim0;       /* 0x06 */
    u16 anim1;       /* 0x08 */
    u16 anim2;       /* 0x0A */
    u16 anim3;       /* 0x0C */
    u16 palette;     /* 0x0E */
    void *sprite;    /* 0x10: owning sprite */
    u8 _pad14[2];
    u16 tailLo;      /* 0x16 */
    u16 tailHi;      /* 0x18 */
};

/* Actor work state reached through the +0x6C pointer plus four. */
struct StatusDisplayWork {
    u8 _pad[0x3C];
    struct StatusDisplayLayer *layer;
};

/* Global status state at 0x02025368. Fields sit at fixed offsets so the
 * two-literal base+offset addressing of the original is preserved. */
struct GameStatusState {
    u8 _pad0[0x8C];
    s16 mode;        /* 0x8C: STATUS_MODE_ALTERNATE selects the alt limit */
    u8 _pad8E[0x2D9 - 0x8E];
    u8 displayActive;/* 0x2D9: nonzero once the status display is active */
    u8 _padDA[0x2DE - 0x2DA];
    u16 displayValue;/* 0x2DE: percentage for scalePercentSaturate16 */
};

extern struct GameStatusState gGameStatus;
extern void *gScriptCmdCallbackTable;
extern void *gScriptStepCallbacks;
u16 scalePercentSaturate16(u16, s32);
void _call_via_r1(void *, void *);
void startScriptStep(void *, void *, void *);
void _call_via_r3(void *, void *, s32, void *);

/* Build the status-display render layer from the global status when it is
 * idle; otherwise just restart the owner's current script step. */
void initStatusDisplayObject(void *arg0) {
    struct StatusDisplayWork *work;
    void *sprite;
    struct GameStatusState *status;
    u8 displayActive;
    u16 displayValue;
    s16 mode;
    s32 scaleLimit;

    work = (struct StatusDisplayWork *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 4);
    sprite = *(void **)((u8 *)arg0 + 0x38);
    status = &gGameStatus;
    displayActive = status->displayActive;

    if (displayActive != 0) {
        *(u8 *)((u8 *)arg0 + (*(s16 *)((u8 *)arg0 + 0x22)) * 2 + STATUS_STEP_TIMER_BYTE) = 0;
        {
            void **callback = &gScriptStepCallbacks;
            _call_via_r3((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, 4, (void *)*callback);
        }
        {
            u8 *step = (u8 *)((u32)(*(s16 *)((u8 *)arg0 + 0x22)) * 2 + (u32)arg0);
            step[STATUS_STEP_TIMER_BYTE] = (u8)(step[STATUS_STEP_TIMER_BYTE] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)((u8 *)arg0 + 0x22)) * 2;
            u8 *script = (u8 *)arg0 + 0x18;
            u8 handlerIndex = *(script + stepOffset);
            u8 **handlerTable = *(u8 **)((u8 *)arg0 + 0x14);
            _call_via_r1(arg0, (s32)handlerTable[handlerIndex]);
        }
    } else {
        work->layer->kind = displayActive;
        work->layer->layer = 2;
        work->layer->priority = 8;
        work->layer->gfxIndex = displayActive;
        work->layer->anim0 = 0x0A;
        work->layer->anim1 = 2;
        work->layer->anim2 = displayActive;
        work->layer->anim3 = displayActive;
        displayValue = status->displayValue;
        mode = status->mode;
        scaleLimit = (mode == STATUS_MODE_ALTERNATE) ? STATUS_SCALE_LIMIT_ALT : STATUS_SCALE_LIMIT_NORMAL;
        work->layer->palette = scalePercentSaturate16(displayValue, scaleLimit);
        work->layer->sprite = sprite;
        work->layer->tailLo = 0x0F;
        work->layer->tailHi = 0x10;
        *(u8 *)((u8 *)arg0 + (*(s16 *)((u8 *)arg0 + 0x22)) * 2 + STATUS_STEP_TIMER_BYTE) = 0;
        {
            void **callback = &gScriptCmdCallbackTable;
            startScriptStep((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, (void *)*callback);
        }
        {
            u8 *step = (u8 *)((u32)(*(s16 *)((u8 *)arg0 + 0x22)) * 2 + (u32)arg0);
            step[STATUS_STEP_TIMER_BYTE] = (u8)(step[STATUS_STEP_TIMER_BYTE] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)((u8 *)arg0 + 0x22)) * 2;
            u8 *script = (u8 *)arg0 + 0x18;
            u8 handlerIndex = *(script + stepOffset);
            u8 **handlerTable = *(u8 **)((u8 *)arg0 + 0x14);
            _call_via_r1(arg0, (s32)handlerTable[handlerIndex]);
        }
    }
}
