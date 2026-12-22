extern s32 sub_08005E80(s32);
extern void *spawnEffectAt(s32, s32, u16);
extern s32 sub_080C31E0(void *, s32);

/* Play sound 0x189, spawn an effect at the object's data position (with a
 * +0x80000 vertical offset), then run the object's cleanup callback. */
void sub_080AE0B8(void *obj) {
    void *data;

    data = *(void **)((u8 *)obj + 0x3C);
    sub_08005E80(0x189);
    spawnEffectAt(*(s32 *)((u8 *)data + 8), *(s32 *)((u8 *)data + 0xC) + 0x80000, 8);
    sub_080C31E0(obj, *(s32 *)((u8 *)obj + 0x24));
}
