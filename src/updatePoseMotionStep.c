s32 setPolarOffset(s32, s32, s32);
void applyDirectionNudge(s32, void *);
void invokeScriptStep(void *, void *, s32);

/** AI step for an object whose motion follows a linked object: refreshes the
 *  linked object, and once the step byte passes 0x18 while the linked object
 *  is not moving, sets the pose's motion value from its facing byte
 *  (-1 -> 0x4800, otherwise 0x3800), zeroes the offset, starts the motion,
 *  then resets the step byte and advances the action script. */
void updatePoseMotionStep(void *actor)
{
    void *work;
    void *pose;
    void *subject;
    s32 *scriptTable;
    s32 facing, minusOne;

    work = *(void **)((s8 *)actor + 0x3C);
    pose = work;
    pose = (s8 *)pose + 0x48;
    subject = *(void **)((s8 *)actor + 0x4C);
    applyDirectionNudge((s32)work, subject);
    if (((u32) *(u8 *)((s8 *)(((*((s16 *)((s8 *)actor + 0x22))) * 2) + actor) + 0x19)) > 0x18U)
    {
        if (*(u8 *)((s8 *)subject + 0x25) == 0)
        {
            facing = *(s8 *)((s8 *)subject + 0x35);
            minusOne = -1;
            if (facing == minusOne)
            {
                *(vu32 *)((s8 *)pose + 0x14) = 0x4800;
            }
            else
            {
                *(vu32 *)((s8 *)pose + 0x14) = 0x3800;
            }
            *(vu32 *)((s8 *)pose + 0x10) = 0;
            setPolarOffset((s32)work, *(vu32 *)((s8 *)pose + 0x14), 0);
            *(u8 *)((s8 *)(((*((s16 *)((s8 *)actor + 0x22))) * 2) + actor) + 0x19) = 0;
            scriptTable = (s32 *)0x08671BB0;
            invokeScriptStep((s8 *)actor + 0x18, (s8 *)actor + 0x22, *scriptTable);
        }
    }
}
