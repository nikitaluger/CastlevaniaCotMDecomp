struct MenuBlinkTimer {
    u16 _0;
    u16 _2;
    u16 _4;
    u16 frames;  /* 6 */
};
struct MenuCursorWork {
    u8 _0[8];
    s32 x;   /* 8 */
    s32 y;   /* 0xC */
    u8 _10[0x38];  /* 0x10 - 0x47 */
    struct MenuBlinkTimer blink;  /* 0x48 */
};
struct MenuCursor {
    u8 _0[0x22];
    s16 scriptIndex;   /* 0x22 */
    u8 _24[0x14];
    void *sprite; /* 0x38 */
    struct MenuCursorWork *work; /* 0x3C */
};
extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern s32 getSpriteFacingSign(void *);
extern s32 signOf(s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gMenuScriptCallback[];

/** Blink timer for a menu cursor: when the cursor is within range of the focus
 *  point, faces the same direction and is close enough vertically, confirms the
 *  selection by clearing the current step's action byte and advancing the menu
 *  script; otherwise just counts the blink timer down. */
void updateMenuCursorSelection(struct MenuCursor *self) {
    void *sprite = self->sprite;
    struct MenuCursorWork *work = self->work;
    struct MenuBlinkTimer *blink = &work->blink;
    if (absXFromFocus(work->x) <= 0x300000 &&
        absYFromFocus(work->y + 0xFFF00000) <= 0x100000 &&
        getSpriteFacingSign(sprite) == signOf(work->x)) {
        u32 stepOffset = (u32)(self->scriptIndex << 1);
        *(u8 *)(stepOffset + (u32)self + 0x17) = 0;
        {
            u32 *slot = gMenuScriptCallback;
            sub_080C31E8((u8 *)self + 0x18, (u8 *)self + 0x22, 4, (s32)*slot);
        }
        return;
    }
    blink->frames--;
}
