extern s32 setAnimationFrame(void *, void *, s32, s32);
extern void spawnEffectAt(s32, s32, s32);
extern void spawnVariant2Effect(s32, s32, s32);
extern s32 sub_080C31E0(s32, s32);
extern s16 signedRemainder(s16, s32);

/* Effect-object update: advances a frame counter, emits trailing particles along a
   rising/swaying path, then calls the object's end callback once the counter expires. */
/* Effect-object update: advances a frame counter, emits trailing particles along a rising/swaying path, then calls the object's end callback once the counter expires. */ void updateTrailingEffect(void *effect) {
    u8 *obj = (u8 *)effect;
    void *sprite = *(void **)(obj + 0x38);
    u8 *data = *(u8 **)(obj + 0x3C);
    u8 *anim = data + 0x34;
    s16 *frameCount = (s16 *)(data + 0x48);
    s32 sinVal;
    s32 spawnX;
    s32 spawnY;
    u32 nextFrame;
    setAnimationFrame(sprite, anim, 2, 0);
    sinVal = sub_080C31E0((*frameCount * 0x480) & 0xFFFF, *(s32 *)0x08671BFC);
    spawnX = *(s32 *)(data + 8) + sinVal * 0x14;
    spawnY = *(s32 *)(data + 0xC) - *frameCount * 0x3000 + (0x80 << 0xA);
    if (signedRemainder(*frameCount, 6) == 1) {
        spawnEffectAt(spawnX, spawnY, 8);
    }
    if (*frameCount == 0x5A) {
        spawnVariant2Effect(*(s32 *)(data + 8), *(s32 *)(data + 0xC) + (s32)0xFFF00000, 8);
    }
    nextFrame = *(u16 *)frameCount + 1;
    *(u16 *)frameCount = nextFrame;
    if ((s16)nextFrame > 0x64) {
        sub_080C31E0((s32)obj, *(s32 *)(obj + 0x24));
    }
}
