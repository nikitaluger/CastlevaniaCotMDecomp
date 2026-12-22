extern u8 gMainWorkspace[];
extern u8 gGameStatus[];
extern s32 applyAreaEffectBehavior(void *);
extern void setSpriteScreenPosition(void *, void *);
extern s32 stepDelayTimer(void *, s32);
extern void configureEffectPart(void *, s16, s16);
extern void sub_08073DFA(void);

void sub_08072ED4(void *arg)
{
    s32 size2_a1_a1;
    s32 size4_a1;
    
    
    s32 size3;
    
    u8 *obj;
    u8 *vec;
    u32 *f6c;
    void *o38;
    u8 *mw;
    u16 tmp;
    u8 sw;

    obj = (u8 *)arg;
    f6c = *(u32 **)(obj + 0x6c);
    o38 = *(void **)(obj + 0x38);
    vec = (u8 *)f6c + 4;

    if (applyAreaEffectBehavior(arg) != 0) {
        return;
    }
    mw = gMainWorkspace;

    {
        u8 state = *(u8 *)(mw + 0x173A);
        size3 = (u8)(state - 0x17);
        do { if ((u32)size3 <= 2) {
            ((void (*)(void *))(*(u32 *)(obj + 0x24)))(arg);
            return;
        } } while (0);
        if (state == 0x2E) {
            ((void (*)(void *))(*(u32 *)(obj + 0x24)))(arg);
            return;
        }
    }

    *(u32 *)((u8 *)f6c + 4) = *(u32 *)(mw + 0x1728);
    *(u32 *)(vec + 4) = *(u32 *)(mw + 0x172C);

    *(u16 *)((u8 *)o38 + 2) = (tmp = (*(u16 *)((u8 *)o38 + 2)) & 0xFFEF);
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
    do { size3 = 0x08479464; } while (0);
    case 0:
    {
        if ((*(u8 *)(mw + 0x173A)) == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479430;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 0, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 1, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 2, 0);
            do { { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } } while (0);
            return;
        } else if ((*(u8 *)(mw + 0x173A)) < 9) { return; }
        else if ((*(u8 *)(mw + 0x173A)) == 10) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479498;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 5, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
            do { } while (0);
            do { } while (0);
        } else if ((*(u8 *)(mw + 0x173A)) == 11) {
            *(u32 *)((u8 *)vec + 0x24) = size3;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 6, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 7, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 8, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
            do { } while (0);
        } else if ((*(u8 *)(mw + 0x173A)) == 12) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479498;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 5, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
        } else { return; }
    }
    case 1:
    {
        if ((*(u8 *)(mw + 0x173A)) == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x08479430;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 0, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 1, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 2, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
        } else if ((*(u8 *)(mw + 0x173A)) < 9) { return; }
        else if ((*(u8 *)(mw + 0x173A)) == 10) {
        
        do { size4_a1 = 0x08479498; } while (0);
            *(u32 *)((u8 *)vec + 0x24) = size4_a1;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 5, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
            do { } while (0);
        } else if ((*(u8 *)(mw + 0x173A)) != 11) {
                   if ((*(u8 *)(mw + 0x173A)) == 12) {
            *(u32 *)((u8 *)vec + 0x24) = size4_a1;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 3, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 4, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 5, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
        } else { return; }
               } else {
            *(u32 *)((u8 *)vec + 0x24) = size3;
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 6, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 7, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 8, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return; } while (0);
            return;
        }
    }
    case 2:
    {
        if ((*(u8 *)(mw + 0x173A)) == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BED4;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) configureEffectPart(vec, 9, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 10, 0);
            do { if (*(u16 *)((u8 *)vec + 0x20) == 8) return; } while (0);
            return;
            do { } while (0);
        } else if ((*(u8 *)(mw + 0x173A)) < 9) { return; }
        else if ((*(u8 *)(mw + 0x173A)) == 10) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BF24;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) configureEffectPart(vec, 11, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 12, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else if ((*(u8 *)(mw + 0x173A)) == 11) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BEFC;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) configureEffectPart(vec, 13, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 14, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else if ((*(u8 *)(mw + 0x173A)) == 12) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847BF24;
            if (*(u16 *)((u8 *)vec + 0x20) == 4) configureEffectPart(vec, 11, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 5) configureEffectPart(vec, 12, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 8) return;
            return;
        } else { return; }
    }
    case 3:
    {
        u8 b = *(u8 *)(mw + 0x173A);
        if (b == 9) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847F554;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 15, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 16, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (b < 9) { return; }
        else if (b == 0) {
        
        
        do { size2_a1_a1 = 0x0847F520; } while (0);
            *(u32 *)((u8 *)vec + 0x24) = size2_a1_a1;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 17, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 18, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (b == 11) {
            *(u32 *)((u8 *)vec + 0x24) = 0x0847F588;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 19, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 20, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 0xC) return;
            return;
        } else if (b == 12) {
            *(u32 *)((u8 *)vec + 0x24) = size2_a1_a1;
            if (*(u16 *)((u8 *)vec + 0x20) == 6) configureEffectPart(vec, 17, 0);
            if (*(u16 *)((u8 *)vec + 0x20) == 7) configureEffectPart(vec, 18, 0);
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
    case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59: case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e: case 0x5f: case 0x60: default:
        return;
    }
}
