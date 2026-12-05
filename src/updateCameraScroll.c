/* Per-frame camera/scroll update for an entity: bail out when a special camera
 * mode owns the position, otherwise reset and re-track the scroll position,
 * spawn a trail object every fourth frame, fire a timed effect, then run the
 * final camera update. */
s32 syncViewPosition(void *a, void *b);
void resetActionResultState(void *a, void *b, void *c, void *d);
void applyScrollOffsets(void *a, void *b);
void *spawnEntity(void *a, s32 b, s32 c, s32 d);
void stepDelayTimer(void *a, void *b);
void startEffectTimer(void *a, s32 b, s32 c);
void sub_0806C6B0(void *a, void *b, void *c, void *d);
void startScriptStep(void *a, void *b, s32 c);

extern s32 gActorResourceTable[];
extern s32 gScriptCmdCallbackTable;

/* Per-frame camera/scroll update for an entity */ void updateCameraScroll(void *entity)
{
    void *self = entity;
    u8 *cam = *(u8 **)((u8 *)self + 0x6C);
    void *pos = cam + 4;
    void *view = *(void **)((u8 *)self + 0x38);
    void *posOut = pos;

    if (syncViewPosition(posOut, posOut) != 0)
        return;

    resetActionResultState(self, view, posOut, posOut);
    applyScrollOffsets(view, posOut);

    {
        s32 *trailCountPtr = (s32 *)(cam + 0xBC);
        s32 trailCount = *trailCountPtr + 1;
        *trailCountPtr = trailCount;
        if ((trailCount & 3) == 0)
        {
            void *trail = spawnEntity(self, 0x26, 0x0A, 0x12);
            if (trail != 0)
                *(s32 *)((u8 *)trail + 0x7C) = *trailCountPtr >> 2;
        }
    }

    {
        void *effectTimer = (u8 *)pos + 0x28;
        stepDelayTimer(effectTimer, view);
        if (*(s32 *)((u8 *)pos + 0xB8) > 0x1FF)
        {
            startEffectTimer(effectTimer, 0, gActorResourceTable[0xE3 << 1]);
            *(s32 *)((u8 *)pos + 0x10C) = *(s32 *)((u8 *)pos + 0x104);
            *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = 0;
            {
                s32 *effectData = &gScriptCmdCallbackTable;
                startScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *effectData);
            }
        }
    }

    sub_0806C6B0(self, view, pos, posOut);
}
