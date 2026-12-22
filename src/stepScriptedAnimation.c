void setAnimationFrame(s32, void *, s32, s32);
void unlinkAndFreeObject(void);
void sub_080C31E8(void *, void *, s32, s32);

/**
 * Per-step actor script callback: starts the companion's animation and an initial velocity, clamps the
 * motion coordinate to the control limit (zeroing velocity on arrival), and when the animation flag is
 * set releases the linked object and redirects the script to its next callback.
 */
void stepScriptedAnimation(void *actor) {
    s32 companion = *(s32 *)((u8 *)actor + 0x38);
    u8 *scriptState = *(u8 **)((u8 *)actor + 0x3C);
    u8 *stateArg = scriptState + 0x34;
    u8 *control = scriptState + 0x48;
    s32 zero;
    u8 *targetObj;
    void **scriptTable;

    setAnimationFrame(companion, stateArg, 0xB, 0);
    targetObj = *(u8 **)(control + 0x34);
    zero = 0;
    targetObj[1] = zero;
    *(s32 *)(scriptState + 0x14) = 0xA000;
    if (*(s32 *)(scriptState + 0x0C) >= *(s32 *)(control + 0x0C)) {
        *(s32 *)(scriptState + 0x0C) = *(s32 *)(control + 0x0C);
        *(s32 *)(scriptState + 0x14) = zero;
    }
    if (*stateArg & 2) {
        if (*(s32 *)(scriptState + 0x0C) >= *(s32 *)(control + 0x0C)) {
            *(s32 *)(scriptState + 0x0C) = *(s32 *)(control + 0x0C);
            *(s32 *)(scriptState + 0x14) = zero;
            if (*(u32 *)(control + 0x34) != 0) {
                unlinkAndFreeObject();
                *(u32 *)(control + 0x34) = zero;
            }
            ((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2)[0x17] = zero;
            scriptTable = (void **)0x08671BD8;
            sub_080C31E8((u8 *)actor + 0x18, (u8 *)actor + 0x22, 1, (s32)*scriptTable);
        }
    }
}
