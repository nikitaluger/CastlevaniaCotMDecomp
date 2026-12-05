struct Obj {
    u8 _0[0x22];
    s16 field22;
    u8 _1[0x38-0x24];
    void *field38;
    void *field3C;
};
extern u16 gSpreadShotAngles[];
extern u32 gScriptCmdCallbackTable;
extern void setAnimationFrame(s32, void*, s32, s32);
extern s32 getSpriteFacingSign(s32);
extern void *spawnType138Effect(s32, s32, u16, s32, s32);
extern void startScriptStep(void*, void*, s32);

/* Fires a spread of angled projectiles on an animation trigger, then clears the actor timer when all shots are spent. */
void fireSpreadProjectileBurst(struct Obj *actor) {
    s32 sprite = (s32)actor->field38;
    void *work = actor->field3C;
    void *anim = (u8*)work + 0x34;
    void *shotState = (u8*)work + 0x48;
    u16 angle;
    setAnimationFrame(sprite, anim, 5, 1);
    if (*((u8*)anim + 1) == 3 && *(s32*)((u8*)anim + 4) == 1) {
        if (getSpriteFacingSign(sprite) < 0) {
            u32 angleTable = (u32)gSpreadShotAngles;
            s32 angleIndex = 6 - *(s16*)((u8*)shotState + 4);
            u16 angleValue = *(u16*)(angleTable + angleIndex * 2);
            angle = (u16)(angleValue + 0x4000);
            spawnType138Effect(*(s32*)((u8*)work+8) + 0xFFE80000, *(s32*)((u8*)work+0xC) + 0xC0000, angle, 0x30000, *(s16*)((u8*)work + 0x1C));
        } else {
            u32 angleTable = (u32)gSpreadShotAngles;
            s32 angleIndex = 6 - *(s16*)((u8*)shotState + 4);
            u16 angleValue = *(u16*)(angleTable + angleIndex * 2);
            angle = (u16)(0x4000 - angleValue);
            spawnType138Effect(*(s32*)((u8*)work+8) + 0x180000, *(s32*)((u8*)work+0xC) + 0xC0000, angle, 0x30000, *(s16*)((u8*)work + 0x1C));
        }
        *(s16*)((u8*)shotState + 4) = *(s16*)((u8*)shotState + 4) - 1;
    }
    if (*(s16*)((u8*)shotState + 4) <= 0) {
        u8 *timerFlags = (u8*)actor + actor->field22 * 2;
        timerFlags[0x19] = 0;
        { u32 *timerCallbacks = &gScriptCmdCallbackTable;
          startScriptStep((u8*)actor + 0x18, (u8*)actor + 0x22, *timerCallbacks); }
    }
}
