void setObjectAnimation(s32, void *, s32, s32);
s32 advanceAnimTrack(s32, void *);
void executeMoveCommand(void *, s32, s32);
void playSound(u32);
s32 absXFromFocus(void *);
s32 absYFromFocus(void *);
void sub_080B7350(void *, s32);
void sub_080B73AC(void *, s32);
void sub_080B7408(void *, s32);

extern u8 gMainWorkspace[];
extern void *gMenuScriptCallback;

void sub_080B3E60(u8 *arg0)
{
    u8 *__base_gMainWorkspace;
    s32 sprite = *(s32 *)(arg0 + 0x38);
    u8 *work = *(u8 **)(arg0 + 0x3c);
    u8 *animator = work + 0x34;
    u8 *stepState = work + 0x48;
    s32 *frameTable;
    s32 frameSum;
    s32 frame;
    s32 diff;
    s32 x;
    s16 slot;

    setObjectAnimation(sprite, animator, 0x2d, 0);
    advanceAnimTrack(sprite, animator);
    executeMoveCommand(work, 0x4000, 0);
    if (0x201 & *(u16 *)(work + 2))
        *(u32 *)(work + 0x10) = 0;
    if (4 & *(u16 *)(work + 2))
        *(u32 *)(work + 0x10) = 0;

    if (stepState[0x1e] == 0)
    {
        frameTable = *(s32 **)(animator + 8);
        frameSum = *(s16 *)(animator + 0xe) + *(u8 *)(animator + 1);
        {
            s32 tableFrame = *frameTable;
            frame = frameSum * 4 + tableFrame - 4;
        }
        if (*(u16 *)(frame + 2) != 0x1f)
            goto end;
        {
            stepState[0x1e] = 1;
            if (4 & *(u16 *)(work + 2))
            {
                __base_gMainWorkspace = gMainWorkspace;
                diff = *(s32 *)(work + 0xc) - *(s32 *)(__base_gMainWorkspace + 0x1750);
                if (diff > 0x500000)
                {
                    s32 flagVal = *(u8 *)(work + 0x69);
                    playSound(0x191);
                    sub_080B7350(arg0, 0);
                    if (flagVal == 1)
                        sub_080B7350(arg0, 1);
                    goto end;
                }
                if (absXFromFocus(*(void **)(work + 8)) > 0x600000)
                    goto loud2;
                if (absXFromFocus(*(void **)(work + 8)) > 0x400000)
                    goto quiet2;
                sub_080B73AC(arg0, 0);
                if (*(u8 *)(work + 0x69) == 1)
                    sub_080B73AC(arg0, 1);
                goto end;
            }
            else
            {
                if (absYFromFocus(*(void **)(work + 0xc)) > 0xfffff)
                    goto loud1;
                if (absXFromFocus(*(void **)(work + 8)) > 0x3fffff)
                    goto loud2;
            }
        quiet2:
            sub_080B7408(arg0, 0);
            if (*(u8 *)(work + 0x69) == 1)
                sub_080B7408(arg0, 1);
            goto end;
        loud2:
            playSound(0x190);
            sub_080B7350(arg0, 0);
            if (*(u8 *)(work + 0x69) == 1)
                sub_080B7350(arg0, 1);
            goto end;
        loud1:
            playSound(0x191);
            sub_080B7350(arg0, 0);
            if (*(u8 *)(work + 0x69) == 1)
                sub_080B7350(arg0, 1);
        }
    }

end:
    if (2 & animator[0])
    {
        if (4 & *(u16 *)(work + 2))
        {
            slot = *(s16 *)(arg0 + 0x22);
            *(u8 *)(arg0 + slot * 2 + 0x17) = 0;
            ((void (*)(u8 *, u8 *, s32))gMenuScriptCallback)(arg0 + 0x18, arg0 + 0x22, 3);
        }
    }
}
