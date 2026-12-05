/* Per-frame camera/scroll update for an entity: bail out when a special camera
 * mode owns the position, otherwise reset and re-track the scroll position,
 * ease one scroll coordinate toward its target, fire a timed effect when the
 * object's countdown expires, then run the final camera update. */
extern s32 syncViewPosition(void *a, void *b);
extern void resetActionResultState(void *a, s32 b, void *c, void *d);
extern void applyScrollOffsets(s32 a, void *b);
extern s32 stepDelayTimer(void *a, s32 b);
extern void startEffectTimer(void *a, s32 b, s32 c);
extern void sub_0806C6B0(void *a, s32 b, void *c, void *d);
extern void startScriptStep(void *a, void *b, s32 c);

extern u8 gActorResourceTable[];
extern u8 gScriptCmdCallbackTable[];

/* Per-frame camera/scroll update for an entity: bail when special camera mode owns position, otherwise reset and re-track scroll position, ease scroll coord toward target, fire timed effect on countdown expiry, run final camera update. */ void updateEntityCameraAlt(void *entity)
{
    void *cam;
    void *pos;
    s32 view;
    s32 delta;
    s32 cur;
    void *timer;
    s32 timerResult;
    u8 *effectTable;

    cam = *(void **)((u8 *)entity + 0x6C);
    pos = (u8 *)cam + 4;
    view = *(s32 *)((u8 *)entity + 0x38);

    if (syncViewPosition(pos, pos) != 0)
        return;

    resetActionResultState(entity, view, pos, pos);

    delta = *(s32 *)((u8 *)cam + 0x110);
    cur = *(s32 *)((u8 *)pos + 4);
    delta = delta - cur;
    if (delta < 0)
        delta += 0xF;
    *(s32 *)((u8 *)pos + 4) = cur + (delta >> 4);

    applyScrollOffsets(view, pos);

    timer = (u8 *)cam + 0x2C;
    timerResult = stepDelayTimer(timer, view);
    if (timerResult == 0) {
        u8 *effectData;
        effectTable = gActorResourceTable;
        effectTable += 0x704;
        startEffectTimer(timer, 0, *(s32 *)effectTable);
        *(s8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22) * 2) + 0x19) = (s8)timerResult;
        effectData = gScriptCmdCallbackTable;
        startScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *(s32 *)effectData);
    }

    sub_0806C6B0(entity, view, pos, pos);
}
