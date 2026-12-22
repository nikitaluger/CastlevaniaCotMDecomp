extern void *sub_0800355C(void);
extern s32 sub_0800168C(void *, s32, s32, s32);
extern void sub_08014288(void *, void *, void *);
extern void sub_080141F8(void *, void *, void *, void *, s32);
extern void sub_0801131C(void *, void *, s32);
extern void *sub_08016190(void);
extern void *spawnObject(void *, s32);
extern void sub_08056B30(void *, s32, void *, s32, s32);
extern void sub_08016664(void *, s32);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E4(void *, void *, u32);
extern void sub_08014290(void);

extern u8 D_02021E90[];
extern u8 D_02025FF0[];
extern u8 D_080CD400[];
extern u8 D_080CFB88[];
extern u8 D_080CFBA8[];
extern u32 D_08671BB0[];

struct E {
    u8 _0; u8 f1; u8 f2; u8 f3;
    u16 f4; u16 f6; u16 f8; u16 fA; u16 fC; u16 fE;
    u32 f10;
};
struct P {
    u8 _0[8];
    u32 f08; u32 f0C;
    u8 _10[0x0C];
    s16 f1C;
    u8 _1E[0x0A];
    struct E *f28;
};
struct TBL { u16 f0; u16 f2; u16 f4; u8 _6[0x0E]; };
extern struct TBL D_080CB2B8[];

/**
 * Script command that spawns a composite actor with three budgeted child effects: allocates its sprite
 * and work state, installs the frame handler, initializes the spawned object from its definition,
 * builds one render layer and three child objects, sets up its six-frame animation, places it against
 * the camera scroll, registers it with the thread and advances the script.
 */
void scriptCmdSpawnThreePartActor(u8 *arg0) {
    void *vAC;
    u8 *sprite;
    struct P *work;
    u8 *anim;
    u8 *animBase;
    u8 *attrTemplate;
    struct E *layer;
    u8 *child;
    u8 *pt, *pb, *base1, *base2;
    u32 idx;

    vAC = *(void **)(arg0 + 0xAC);
    sprite = sub_0800355C();
    if (sprite == NULL) {
sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
return;
}
    *(void **)(arg0 + 0x38) = sprite;
    sub_0800168C(arg0, 0, 0x64, 0);
    if (*(u32 *)(arg0 + 0x3C) == 0) {
sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
return;
}
    *(u32 *)(sprite + 0x1C) = 0x80000009;
    work = *(struct P **)(arg0 + 0x3C);
    anim = (u8 *)work + 0x34;
    animBase = (u8 *)work + 0x48;
    sub_08014288(arg0, (u8 *)work, (void *)sub_08014290);
    sub_080141F8(arg0, sprite, (u8 *)work, vAC, 0x0F);
    sub_0801131C(sprite, anim, (s32)D_080CD400 + *(s16 *)((u8 *)work + 0x1C) * 0xC);
    attrTemplate = D_080CFB88;
    layer = sub_08016190();
    work->f28 = layer;
    if (layer == NULL) {
sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
return;
}

    layer->f1 = 5;
    work->f28->f2 = 8;
    work->f28->f3 = 1;
    work->f28->f4 = D_080CB2B8[*(s16 *)((u8 *)work + 0x1C)].f0;
    work->f28->f6 = *(u16 *)(attrTemplate + 0);
    work->f28->f8 = *(u16 *)(attrTemplate + 2);
    work->f28->fA = *(u16 *)(attrTemplate + 4);
    work->f28->fC = *(u16 *)(attrTemplate + 6);
    work->f28->fE = D_080CB2B8[*(s16 *)((u8 *)work + 0x1C)].f4;
    work->f28->f10 = (u32)sprite;

    child = spawnObject(arg0, 0x159);
    if (child == NULL) {
sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
return;
}
    *(u32 *)(child + 0x4C) = *(u32 *)((u8 *)work + 0x08);
    *(u32 *)(child + 0x5C) = *(u32 *)((u8 *)work + 0x0C);
    child = spawnObject(arg0, 0x15A);
    if (child == NULL) {
sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
return;
}
    *(u32 *)(child + 0x4C) = *(u32 *)((u8 *)work + 0x08);
    *(u32 *)(child + 0x5C) = *(u32 *)((u8 *)work + 0x0C);
    child = spawnObject(arg0, 0x15B);
    if (child == NULL) {
sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
return;
}
    goto body;


    sub_080C31E0(arg0, *(void **)(arg0 + 0x24));
    return;

body:
    *(u32 *)(child + 0x4C) = *(u32 *)((u8 *)work + 0x08);
    *(u32 *)(child + 0x5C) = *(u32 *)((u8 *)work + 0x0C);

    sub_08056B30(animBase, 6, D_080CFBA8, 4, 4);

    pt = D_02021E90;
    pb = D_02025FF0;
    pb += 0x18A8;
    idx = ((u32)*pb + 1) * 0x40;
    base1 = pt + 0x1278;
    *(u32 *)(sprite + 0x14) = *(u32 *)((u8 *)work + 0x08) - ((*(u32 *)(base1 + idx) + 0x8000) & 0xFFFF0000);
    idx = ((u32)*pb + 1) * 0x40;
    base2 = pt + 0x127C;
    *(u32 *)(sprite + 0x18) = *(u32 *)((u8 *)work + 0x0C) - ((*(u32 *)(base2 + idx) + 0xFFFF8000) & 0xFFFF0000);

    sub_08016664(arg0, 0);
    {
        u16 h = *(u16 *)(arg0 + 2);
        h |= 0x1000;
        *(u16 *)(arg0 + 2) = h;
    }
    *(u8 *)((u32)(*(s16 *)(arg0 + 0x22) * 2) + (u32)arg0 + 0x19) = 0;
    {
        u32 *wp = (u32 *)D_08671BB0;
        u8 *p18 = arg0 + 0x18;
        sub_080C31E4(p18, arg0 + 0x22, *wp);
        {
            u8 *q2 = (u8 *)((u32)(*(s16 *)(arg0 + 0x22) * 2) + (u32)arg0 + 0x19);
            *q2 = (u8)(*q2 + 1);
            q2 = p18;
            q2 += *(s16 *)(arg0 + 0x22) * 2;
            {
                u8 c = *q2;
                void *fn = ((void **)*(void **)(arg0 + 0x14))[c];
                sub_080C31E0(arg0, fn);
            }
        }
    }
}
