extern void spawnTimedRandomEffect(u8, void *);
extern void sub_08005E80(s32);
extern void sub_080B0908(s32);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];

struct S_02025FF0_1754 {
    u8 _0x000[0x1754];
    s32 nextIndex;
};
extern struct S_02025FF0_1754 gMainWorkspace;

/** Per-frame update of a descending projectile: spawns its trail effect and
 *  moves it 0x20000 units down. Once it passes 0x740000 it clamps there,
 *  raises the global object index to at least 0x11, plays sound 0x171,
 *  flags its aim state and advances the action script. */
void updateDescendingProjectile(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *aim = work + 0x48;
    s32 newY;

    spawnTimedRandomEffect(*(u8 *)(work + 0x244), work + 0x68);

    newY = *(s32 *)(work + 0xC) + 0x20000;
    *(s32 *)(work + 0xC) = newY;
    if (newY > 0x740000) {
        if (gMainWorkspace.nextIndex <= 0x10) {
            gMainWorkspace.nextIndex = 0x11;
        }
        sub_08005E80(0x171);
        sub_080B0908(*(s32 *)(aim + 0x30));
        *(s32 *)(work + 0xC) = 0x740000;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *scriptHandlers = (s32 *)0x08671BB0;
            invokeScriptStep(self + 0x18, self + 0x22, *scriptHandlers);
        }
    }
}
