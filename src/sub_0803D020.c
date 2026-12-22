extern s32 spawnEffectAt(s32, s32, s32);
extern s32 sub_080C31E0(void *, s32);

/* Spawn a kind-1 effect at the sub-object's fixed-point position (+8, +0xC)
 * with parameter 8, then advance the script. */
void sub_0803D020(void *arg0) {
    void *sub;

    sub = *(void **)((s8 *)arg0 + 0x3C);
    spawnEffectAt(*(s32 *)((s8 *)sub + 8), *(s32 *)((s8 *)sub + 0xC), 8);
    sub_080C31E0(arg0, *(s32 *)((s8 *)arg0 + 0x24));
}
