extern u8 gMainWorkspace[];
extern u8 gGameStatus[];
extern s32 applyAreaEffectBehavior(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern s32 stepDelayTimer(void *, s32);
extern void sub_08084428(void *, s16, s16);
extern void sub_08073DFA(void);

void sub_08072ED4(void *arg)
{
    u8 *obj;
    u32 *f6c;
    u8 *vec;
    void *o38;
    u8 *mw;
    u16 tmp;
    u8 sw;

    obj = (u8 *)arg;
    o38 = *(void **)(obj + 0x38);
    f6c = *(u32 **)(obj + 0x6c);
    vec = (u8 *)f6c + 4;
    mw = gMainWorkspace;

    if (applyAreaEffectBehavior(arg, o38, vec) != 0) {
        return;
    }

    {
        u8 state = *(u8 *)(mw + 0x173A);
        s32 v = (u8)(state - 0x17);
        if ((u32)v <= 2) {
            ((void (*)(void *))(*(u32 *)(obj + 0x24)))(arg);
            return;
        }
        if (state == 0x2E) {
            ((void (*)(void *))(*(u32 *)(obj + 0x24)))(arg);
            return;
        }
    }

    *(u32 *)((u8 *)f6c + 4) = *(u32 *)(mw + 0x1728);
    *(u32 *)(vec + 4) = *(u32 *)(mw + 0x172C);

    tmp = (*(u16 *)((u8 *)o38 + 2)) & 0xFFEF;
    *(u16 *)((u8 *)o38 + 2) = tmp;
    {
        u16 v = *(u16 *)((u8 *)*(void **)((u8 *)*(void **)(obj + 0x28) + 0x38) + 2);
        *(u16 *)((u8 *)o38 + 2) = tmp | (v & 0x10);
    }

    setSpriteScreenPosition(o38, vec);
    *(u16 *)((u8 *)o38) = *(u16 *)(mw + 0x18C2);

    if (stepDelayTimer((u8 *)f6c + 0x20, (s32)o38) == 0) {
        sub_08073DFA();
    }

    sw = *(u8 *)((u8 *)f6c + 0x55);
    if ((u8)(sw - 0x11) > 0x49) {
        return;
    }

    switch (sw - 0x11) {
    case 0:
    {
        sw = *(u8 *)(mw + 0x173A);
        if (sw == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479430;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 0, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 1, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 2, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (sw < 9) { return; }
        else if (sw == 10) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479498;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 5, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (sw == 11) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479464;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 6, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 7, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 8, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (sw == 12) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479498;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 5, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else { return; }
    }
    case 1:
    {
        sw = *(u8 *)(mw + 0x173A);
        if (sw == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479430;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 0, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 1, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 2, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (sw < 9) { return; }
        else if (sw == 10) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479498;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 5, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (sw == 11) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479464;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 6, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 7, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 8, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (sw == 12) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479498;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 5, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else { return; }
    }
    case 2:
    {
        sw = *(u8 *)(mw + 0x173A);
        if (sw == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BED4;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) sub_08084428(vec, 9, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 10, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else if (sw < 9) { return; }
        else if (sw == 10) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BF24;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) sub_08084428(vec, 11, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 12, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else if (sw == 11) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BEFC;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) sub_08084428(vec, 13, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 14, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else if (sw == 12) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BF24;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) sub_08084428(vec, 11, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) sub_08084428(vec, 12, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else { return; }
    }
    case 3:
    {
        u8 b = *(u8 *)(mw + 0x173A);
        if (b == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847F554;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 15, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 16, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (b < 9) { return; }
        else if (b == 10) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847F520;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 17, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 18, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (b == 11) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847F588;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 19, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 20, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (b == 12) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847F520;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) sub_08084428(vec, 17, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) sub_08084428(vec, 18, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else { return; }
    }
    case 4:
        return;
    case 5:
        return;
    case 6:
        return;
    case 7:
        return;
    case 8:
        return;
    case 9:
        return;
    case 48:
        return;
    case 49:
        return;
    case 50:
        return;
    case 51:
        return;
    case 52:
        return;
    case 53:
        return;
    case 54:
        return;
    case 55:
        return;
    case 56:
        return;
    case 57:
        return;
    case 69:
        return;
    case 73:
        return;
    default:
        return;
    }
}
