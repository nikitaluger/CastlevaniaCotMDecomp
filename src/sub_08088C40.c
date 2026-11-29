extern void playSound(u16);
extern void setGameStatusBit(s32);
extern void sub_080C31E0(void *, void *);
extern void stepDelayTimer(void *, void *);
extern void sub_0806D588(void *, void *);

struct WS {
    u8 _0[0x1C];
    s32 state1C;
    u8 _1[0x14B8];
    u16 off14D8;
    u16 timer14DA;
};
extern struct WS gMainWorkspace;

void sub_08088C40(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *mover = *(u8 **)(self + 0x6C);
    u8 *moverPos = mover + 4;
    u8 *sprite = *(u8 **)(self + 0x38);

    *(s32 *)(mover + 4) += *(s32 *)(moverPos + 8);
    if (--*(s32 *)(moverPos + 0x14) == 0) {
        playSound(0x69);
        *(s32 *)(moverPos + 0x14) = 0x20;
    }
    if (*(s32 *)(mover + 4) < (s32)0xFFF00000) {
        gMainWorkspace.state1C = 2;
        setGameStatusBit(0xBD);
        gMainWorkspace.off14D8 = 0xFFF4;
        gMainWorkspace.timer14DA = 0xA;
        sub_080C31E0(self, *(void **)(self + 0x24));
    } else {
        stepDelayTimer(mover + 0x20, sprite);
        sub_0806D588(sprite, moverPos);
    }
}
