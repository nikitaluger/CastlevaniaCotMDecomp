extern s32 sub_08005910(s32, s32);
extern void sub_080114DC(void *, s32, s16, s32);
extern u8 gWeaponStateAnimIds[];

/**
 * Lays out a scripted weapon's seven part sprites: each part is placed at the owner's position plus
 * its stored offset and given the aim angle, the owner's facing flag is updated from that angle, the
 * projected position is written back to the workspace, and the weapon animation is selected from the
 * state table.
 */
void updateWeaponPartLayout(u8 *self, u8 *owner, s32 animObj, u8 *work, u8 *state) {
    u8 *refY;
    u8 *posX;
    u8 *posY;
    u8 *animIndex;
    u8 *angleMode;
    s32 angle;
    u32 partIndex;

    if (*(u8 *)(self + 0x4C) == (*(u32 *)(self + 0x9C) & 1)) {
        return;
    }

    angle = sub_08005910(
        *(u32 *)(state + 0x1C) - *(u32 *)(state + 0x08),
        *(u32 *)(state + 0x18) - *(u32 *)(state + 0x04));

    partIndex = 0;
    posX = state + 0x90;
    posY = state + 0x94;
    refY = state + 0x80;
    angleMode = state + 0xA7;
    animIndex = state + 0xA6;

    {
        u8 *partSlot = state + 0x10;
        s32 partOffset = 0;
        u8 *partXBase = state + 0x04;
        u8 *partYBase = state + 0x08;
        do {
            *(s32 *)((u8 *)(*(volatile u32 *)(partSlot)) + 0x5C) = *(s32 *)(partXBase + partOffset) + *(s32 *)(self + 0x5C);
            *(s32 *)((u8 *)(*(volatile u32 *)(partSlot)) + 0x6C) = *(s32 *)(partYBase + partOffset) + *(s32 *)(self + 0x6C);
            *(s16 *)((u8 *)(*(volatile u32 *)(partSlot)) + 0x8C) = (s16)angle;
            partSlot += 0x14;
            partOffset += 0x14;
            partIndex++;
        } while (partIndex <= 6);
    }

    {
        s32 dx = *(u32 *)(posX) - *(u32 *)(state + 0x7C);
        s32 dy = *(u32 *)(posY) - *(u32 *)(refY);

        if ((u32)(angle + 0xFFFFBFFF) <= 0x00007FFE) {
            *(u16 *)(owner + 0x02) = (u16)(*(u16 *)(owner + 0x02) & 0xFFEF);
        } else {
            { u16 attr = *(volatile u16 *)(owner + 0x02); *(u16 *)(owner + 0x02) = (u16)(attr | 0x0010); }
        }

        *(u32 *)(work + 0x08) = *(volatile u32 *)(posX) + *(s32 *)(self + 0x5C);
        *(u32 *)(work + 0x0C) = *(volatile u32 *)(posY) + *(s32 *)(self + 0x6C);

        if (*(u8 *)(angleMode) != 0) {
            angle = sub_08005910(dy, dx);
            angle &= 0xFFFF;
            if (*(u8 *)(angleMode) == 2) {
                angle += *(u32 *)(state + 0xA0);
            }
            if (*(u16 *)(owner + 0x02) & 0x0010) {
                *(u16 *)(owner + 0x08) = (u16)angle;
            } else {
                *(u16 *)(owner + 0x08) = (u16)(-0x8000 - angle);
            }
        }
    }

    {
        u8 *animTable = gWeaponStateAnimIds;
        s16 animId = *(s16 *)(animTable + (*(u8 *)(animIndex)) * 2);
        sub_080114DC(owner, animObj, animId, 0);
    }
}
