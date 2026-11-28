struct TimerStruct_0805569C {
    u16 _0;
    u16 _2;
    u16 _4;
    u16 timer;  /* 6 */
};
struct Work_0805569C {
    u8 _0[8];
    s32 x;   /* 8 */
    s32 y;   /* 0xC */
    u8 _10[0x38];  /* 0x10 - 0x47 */
    struct TimerStruct_0805569C ts;  /* 0x48 */
};
struct Obj_0805569C {
    u8 _0[0x22];
    s16 step;   /* 0x22 */
    u8 _24[0x14];
    void *sprite; /* 0x38 */
    struct Work_0805569C *work; /* 0x3C */
};
extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern s32 getSpriteFacingSign(void *);
extern s32 signOf(s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gMenuScriptCallback[];

void sub_0805569C(struct Obj_0805569C *self) {
    void *sprite = self->sprite;
    struct Work_0805569C *work = self->work;
    struct TimerStruct_0805569C *ts = &work->ts;
    if (absXFromFocus(work->x) <= 0x300000 &&
        absYFromFocus(work->y + 0xFFF00000) <= 0x100000 &&
        getSpriteFacingSign(sprite) == signOf(work->x)) {
        u32 off = (u32)(self->step << 1);
        *(u8 *)(off + (u32)self + 0x17) = 0;
        {
            u32 *slot = gMenuScriptCallback;
            sub_080C31E8((u8 *)self + 0x18, (u8 *)self + 0x22, 4, (s32)*slot);
        }
        return;
    }
    ts->timer--;
}
