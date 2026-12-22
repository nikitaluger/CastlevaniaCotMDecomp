extern void sub_080B0698(void *, s32, s32, u16);
extern s32 sub_080C31E0(s32, s32);
extern void sub_080C31E4(void *, void *, void *);
extern s32 D_08671BFC;
extern u8 D_081022A0[];
extern s32 D_08671BB0;

/**
 * Positions seven child objects in an orbit around the actor using a trig table
 * and the current script step, then restarts the script when step 0x16 is reached.
 */
void updateOrbitingChildPositions(u8 *actor) {
    u8 *actorBytes = actor;
    u8 *work = *(u8 **)(actorBytes + 0x3C);
    u8 *slotPtr = work + 0x48;
    s32 *trigTable = &D_08671BFC;
    s32 sinVal = sub_080C31E0(*(s32 *)(actorBytes + 0x6C), *trigTable) >> 8;
    s32 cosVal = sub_080C31E0(*(s32 *)(actorBytes + 0x6C) + 0x4000, *trigTable) >> 8;
    u32 i = 0;
    u8 *offsetTable = D_081022A0;
    s16 scriptIndex;
    u8 step;
    s32 stepMinus1, tableOffset, radius;
    u32 *slot;
    u32 child;
    s32 x, y;
    u16 angle;
    do {
        scriptIndex = *(s16 *)(actorBytes + 0x22);
        step = actorBytes[scriptIndex * 2 + 0x19];
        stepMinus1 = step - 1;
        tableOffset = stepMinus1 << 3;
        tableOffset = tableOffset - stepMinus1;
        tableOffset = tableOffset + i;
        tableOffset = tableOffset << 2;
        radius = *(s32 *)(offsetTable + tableOffset) >> 8;
        x = *(s32 *)(work + 8) + cosVal * radius;
        y = *(s32 *)(work + 0xC) + sinVal * radius;
        slot = (u32 *)slotPtr;
        child = *slot;
        slot++;
        angle = (u16)*(s32 *)(actorBytes + 0x6C);
        sub_080B0698((void *)child, x, y, angle);
        i++;
        slotPtr = (u8 *)slot;
    } while (i <= 6);
    scriptIndex = *(s16 *)(actorBytes + 0x22);
    if (actorBytes[scriptIndex * 2 + 0x19] == 0x16) {
        u8 *scriptState, *scriptIndexPtr;
        s32 *scriptCallbacks;
        actorBytes[scriptIndex * 2 + 0x19] = 0;
        scriptCallbacks = &D_08671BB0;
        scriptState = actorBytes + 0x18;
        scriptIndexPtr = actorBytes + 0x22;
        sub_080C31E4(scriptState, scriptIndexPtr, (void *)*scriptCallbacks);
    }
}
