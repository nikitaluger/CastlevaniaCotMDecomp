/* sub_08097F88: scripted multi-hit attack driver.  Manages the strike window,
 * the per-frame hit countdown, the two placement branches against the camera
 * scroll rows, and the entity hit test that starts the next strike. */
extern s32 moduloInt(s32 a, s32 b);
extern s32 hitTestEntities(void *obj);
extern s32 terrainHasSolidFlags(u32 x, u32 y);
extern s32 sub_0806D5C4(s32 a, s32 b);
extern void sub_0808D7BC(s32 x, s32 y, s32 n, s32 z);
extern void sub_080158BC(u8 *c, u8 *e);

extern u8 gSpriteKindTable[];
extern u8 gEffectGfxTable[];

struct WsFields {
    u8 _0[0x174C];
    s32 f174C;            /* 0x174C */
    u8 _1750[0x18A8 - 0x1750];
    u8 liveMapIndex;      /* 0x18A8 */
    u8 _18A9[0x18BE - 0x18A9];
    s16 f18BE;            /* 0x18BE */
};
extern struct WsFields gMainWorkspace;

struct CamFields {
    u8 _0[0x1278];
    u32 rows[256][16];    /* 0x1278: 64-byte scroll rows */
};
extern struct CamFields gCameraState;

typedef struct Rec_sub_08097F88_d {
    u8 pad0[0x1];
    u8 m1;
    u8 pad2[0x2];
    u16 m4;
    u8 pad6[0x20];
    s16 m26;
    s16 m28;
    u16 m2A;
    u8 pad2C[0x4];
    s16 m30;
    s16 m32;
} Rec_sub_08097F88_d;
s32 sub_08097F88(s32 a, u8 *b, u8 *c, Rec_sub_08097F88_d *d)
{
    u8 *ent;
    s32 ret;
    s32 cnt;
    s32 lim;
    s32 t;
    s32 x;
    s32 y;
  s32 y_web;
    u16 upd1;

    ret = 3;
    if (a == 0 || a == ret)
        *(u16 *)(c + 0) &= 0xFFFD;
    upd1 = d->m4;
    upd1 &= 0xFDFF;
    d->m4 = upd1;
    ret = 0;
    if (*(u16 *)(c + 0) & 1) {
        d->m1 &= 0xFA;
        return 0;
    }
    if (*(s16 *)(c + 0x20) > 0) {
        if (a == 2 || a == 3) {
            switch (moduloInt(*(s16 *)(c + 0x20), 3)) {
            case 0:
                *(u16 *)b = (*(u16 *)b & 0x0FFF) | 0xD000;
                break;
            case 1:
                *(u16 *)b = (*(u16 *)b & 0x0FFF) | 0xC000;
                break;
            }
            *(u16 *)(c + 0x20) -= 1;
        }
        d->m4 |= 0x200;
        hitTestEntities(d);
        return 0;
    }
    if (*(u16 *)(c + 0) & 2)
        return 0;
    if (!(d->m1 & 4))
        return 0;

    if (gMainWorkspace.f18BE == 0) goto tail;
    if (*(s16 *)(gEffectGfxTable + *(s16 *)(c + 0x1C) * 40 + 2) == 0) goto tail;
    if (*(u32 *)(c + 0x30) == 0) goto tail;
    if (*(u16 *)(c + 4) & 0x200) goto tail;
    if (!(*(u16 *)(c + 4) & 0x100)) {
        if (terrainHasSolidFlags(*(u32 *)(c + 8), *(u32 *)(c + 12) + 0x10000) != 1)
            goto tail;
    }

    cnt = (u16)sub_0806D5C4((u16)gMainWorkspace.f18BE,
                            *(u16 *)(gSpriteKindTable + *(s16 *)(c + 0x1C) * 20 + 6));
    if (cnt <= 0)
        cnt = 1;
    *(s32 *)(c + 0x18) -= cnt;
    if (gMainWorkspace.f174C < d->m30) {
        x = ((d->m30 << 16) + 0x8000 +
             gCameraState.rows[gMainWorkspace.liveMapIndex + 1][0]) -
            (d->m26 << 16);
    } else {
        x = ((d->m30 << 16) + 0x8000 +
             gCameraState.rows[gMainWorkspace.liveMapIndex + 1][0]) +
            (d->m26 << 16);
    }
    y = ((d->m32 << 16) + 0xFFFF8000 +
         gCameraState.rows[gMainWorkspace.liveMapIndex + 1][1]) -
        (d->m28 << 16);
    sub_0808D7BC(x, y, cnt, 0);
    if (*(s32 *)(c + 0x18) <= 0) {
        *(s32 *)(c + 0x18) = 0;
        *(u16 *)(c + 0) |= 1;
    } else {
        *(u16 *)(c + 0) |= 2;
    }
    *(u16 *)(c + 0x20) = 30;
    return 0;

tail:
    ret = hitTestEntities(d);
    if (ret == 0)
        return 0;
    if (d->m4 & 0x100) {
        *(u16 *)(c + 0) |= 0x10;
        return ret;
    }
    ent = (u8 *)ret;
    t = *(u16 *)(ent + 0x2A) & 0x0F;
    lim = d->m2A & 0x0F;
    cnt = (u16)sub_0806D5C4(*(u16 *)(ent + 0x2C),
                            *(u16 *)(gSpriteKindTable + *(s16 *)(c + 0x1C) * 20 + 6));
    if (lim != 0 && t == lim)
        cnt >>= 1;
    if (cnt <= 0)
        cnt = 1;
    *(s32 *)(c + 0x18) -= cnt;
    if (*(s16 *)(ent + 0x30) < d->m30) {
        x = ((d->m30 << 16) + 0x8000 +
             gCameraState.rows[gMainWorkspace.liveMapIndex + 1][0]) -
            (d->m26 << 16);
    } else {
        x = ((d->m30 << 16) + 0x8000 +
             gCameraState.rows[gMainWorkspace.liveMapIndex + 1][0]) +
            (d->m26 << 16);
    }
    y_web = ((d->m32 << 16) + 0xFFFF8000 +
         gCameraState.rows[gMainWorkspace.liveMapIndex + 1][1]) -
        (d->m28 << 16);
    sub_0808D7BC(x, y_web, cnt, 0);
    if (*(u32 *)(c + 0x30) != 0)
        *(u32 *)(*(u32 *)(c + 0x30) + 8) = (u32)ent;
    if (*(s32 *)(c + 0x18) <= 0) {
        *(s32 *)(c + 0x18) = 0;
        *(u16 *)(c + 0) |= 1;
    } else {
        *(u16 *)(c + 0) |= 2;
    }
    if (*(s16 *)(ent + 0x2E) != 0)
        *(u16 *)(c + 0x20) = *(u16 *)(ent + 0x2E);
    else
        *(u16 *)(c + 0x20) = 30;
    sub_080158BC(c, ent);
    return ret;
}
