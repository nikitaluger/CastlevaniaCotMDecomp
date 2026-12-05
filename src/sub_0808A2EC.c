extern u32 gMainWorkspace[];
extern u32 gScriptCmdCallbackTable;

void stepDelayTimer(void *, void *);
void sub_0806D588(void *, void *);
void sub_080C31E0(void *, void *);
void startScriptStep(void *, void *, u32);

/* Refresh an entity's display: redraw it from its sprite in the normal mode,
 * or update only its render object's screen position in the special mode. */
void sub_0808A2EC(void *entity)
{
    void *pos = *(u8 **)((u8 *)entity + 0x6C) + 4;
    void *screenObj = *(void **)((u8 *)entity + 0x38);

    if (gMainWorkspace[4] == 0)
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
    else
        sub_0806D588(screenObj, pos);
}
