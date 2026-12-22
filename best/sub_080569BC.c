#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
struct Motion569BC { u8 pad[8]; s32 x, y, vx, vy; };
struct Ws569BC { u8 pad[0x174C]; s32 scrollX, scrollY; };
extern struct Ws569BC gMainWorkspace;
extern u8 D_080CFBF8[];
extern void advanceMotion(struct Motion569BC *, s32);
extern void invokeScriptStep(void *, void *, u32);
extern void stepAnimationTimer(u32, u32, void *, u8, u8);

void sub_080569BC(u8 *entity) {
    u8 *sprite = (u8 *)U32(entity, 0x38);
    register struct Motion569BC *work = (struct Motion569BC *)U32(entity, 0x3c);
    u8 *anim = (u8 *)work + 0x34;
    u8 *state = (u8 *)work + 0x48;
    u8 *tbl = D_080CFBF8;

    if (U32(state, 0xc) == (s32)(U8(tbl, U8(entity, 0x78) * 36 + 0x20) - 4)) {
        work->vx = (gMainWorkspace.scrollX - work->x) >> 4;
        work->vy = (gMainWorkspace.scrollY - work->y) >> 4;
        goto tail;
    }
    if ((u32)U32(state, 0xc) <= (u32)(U8(tbl, U8(entity, 0x78) * 36 + 0x20) - 4)) goto check2;
    if ((u32)U32(state, 0xc) >= (u32)(U8(tbl, U8(entity, 0x78) * 36 + 0x20) + 0x18)) goto check2;
    advanceMotion(work, 0);
    goto tail;
check2:
    if (U32(state, 0xc) == (s32)(U8(tbl, U8(entity, 0x78) * 36 + 0x20) + 0x18)) {
        work->vx = (~work->vx + 1) >> 1;
        work->vy = (~work->vy + 1) >> 1;
    } else if ((u32)U32(state, 0xc) > (u32)(U8(tbl, U8(entity, 0x78) * 36 + 0x20) + 0xA4)) {
        if ((u32)U32(state, 0xc) < (u32)(U8(tbl, U8(entity, 0x78) * 36 + 0x20) + 0xD4))
            advanceMotion(work, 0);
    }
tail:
    U32(state, 0xc) = U32(state, 0xc) + 1;
    if (U8(entity, 0x6c) == 0) {
        do { do { do { U32(state, 0xc) = 0; } while (0); } while (0); } while (0);
        U8(entity + S16(entity, 0x22) * 2, 0x19) = 0;
        invokeScriptStep(entity + 0x18, entity + 0x22, *(u32 *)0x08671BC0);
    }
    do { stepAnimationTimer((u32)sprite, (u32)anim, state, 0xc, 8); } while (0);
}
