struct S_02025FF0 {
    u8 _0x000[0x1C];
    s32 field1C;
    u8 _0x020[0x14D8 - 0x20];
    u16 field14D8;
    u16 field14DA;
};
extern struct S_02025FF0 gMainWorkspace;

void stepDelayTimer(void *, void *);
void playSound(s32);
void setSpriteScreenPosition(void *, void *);
void sub_080C31E0(void *, s32);

/* Updates a moving object by advancing its position and periodic sound timer,
 * then triggers the offscreen event and returns when it leaves the screen. */
void updateMovingObjectOffscreen(void *actor)
{
    void *work;
    void *pos;
    void *sprite;
    s32 timer;

    work = *(void **)((s8 *)actor + 0x6C);
    pos = (s8 *)work + 4;
    sprite = *(void **)((s8 *)actor + 0x38);
    *(s32 *)((s8 *)work + 4) = *(s32 *)((s8 *)work + 4) + *(s32 *)((s8 *)pos + 8);
    timer = *(s32 *)((s8 *)pos + 0x14) - 1;
    *(s32 *)((s8 *)pos + 0x14) = timer;
    if (timer == 0) {
        playSound(0x69);
        *(s32 *)((s8 *)pos + 0x14) = 0x10;
    }
    if ((u32)(*(s32 *)((s8 *)sprite + 0x14) + 0x100000) > 0x1180000U) {
        gMainWorkspace.field1C = 2;
        gMainWorkspace.field14D8 = 0xFFF4;
        gMainWorkspace.field14DA = 9;
        sub_080C31E0(actor, *(s32 *)((s8 *)actor + 0x24));
        return;
    }
    stepDelayTimer((s8 *)work + 0x20, sprite);
    setSpriteScreenPosition(sprite, pos);
}
