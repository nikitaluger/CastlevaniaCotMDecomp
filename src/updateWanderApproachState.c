extern void setAnimationFrame(void *owner, void *anim, s32 dir, s32 flag);
extern s32 isObjectInView(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 scaleByRandom(s32 a);
extern s32 getSpriteFacingSign(void *owner);
extern s32 signOf(void *p);
extern s32 absXFromFocus(void *p);
extern void _call_via_r3(void *a, void *b, s32 c, void *fn);

/** Updates a wandering/approach AI state: animates, periodically checks for a
 * nearby target to enter an attack script step, flips facing when needed, and
 * sets horizontal movement based on facing. */
void updateWanderApproachState(u8 *obj)
{
s16 __repair_literal;

    u8 *owner = *(u8 **)(obj + 0x38);
    u8 *work = *(u8 **)(obj + 0x3C);
    u8 *anim = work + 0x34;
    u8 *mover = work + 0x48;

    setAnimationFrame(owner, anim, 5, 1);

    *(u16 *)(mover + 2) = *(u16 *)(mover + 2) - 1;

    if ((s16)*(u16 *)(mover + 2) < 0) {
        *(u16 *)(mover + 2) = 0xB4;
        if (isObjectInView(*(s32 *)(work + 8), *(s32 *)(work + 0xC), -18, 18, -16, -8) == 1) {
            *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
            {
                void **fn = (void **)0x08671BD0;
                _call_via_r3(obj + 0x18, obj + 0x22, 3, *fn);
            }
            return;
        }
    }

    { if (*(u16 *)(work + 2) & 1) {
        *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
        {
            void **fn = (void **)0x08671BD0;
            _call_via_r3(obj + 0x18, obj + 0x22, 0, *fn);
        }
        return;
    } }

    *(u16 *)(mover + 0) = *(u16 *)(mover + 0) - 1;
__repair_literal = 0;


    if ((s16)*(u16 *)(mover + 0) < __repair_literal) {
        *(u16 *)(mover + 0) = scaleByRandom(0x5B) + 0x5A;
        if (getSpriteFacingSign(owner) != signOf(*(void **)(work + 8))) {
            *(u16 *)(owner + 2) = *(u16 *)(owner + 2) ^ 0x10;
        } else if (absXFromFocus(*(void **)(work + 8)) > 0x500000) {
            *(u8 *)(obj + 0x19 + *(s16 *)(obj + 0x22) * 2) = 0;
            {
                void **fn = (void **)0x08671BD0;
                _call_via_r3(obj + 0x18, obj + 0x22, 0, *fn);
            }
            return;
        }
    }

    if (getSpriteFacingSign(owner) > 0) {
        *(s32 *)(work + 0x10) = -0x3000;
    } else {
        *(s32 *)(work + 0x10) = 0x3000;
    }
}
