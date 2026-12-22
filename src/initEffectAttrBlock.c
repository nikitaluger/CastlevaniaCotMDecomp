extern s16 scalePercentSaturate16(u16, s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

struct S_02025368 { u8 _pad[0x2DE]; u16 v; };
extern struct S_02025368 gGameStatus;

struct A_6EC60 {
    u8 _0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    s32 f10;
    u16 _14;
    u16 f16;
    u16 f18;
};
struct B_6EC60 { u8 _0[0x3C]; struct A_6EC60 *p; };

/* Initialize a scripted effect's attribute block from a percentage of a global
 * gauge, clear its state byte, then advance and dispatch its script callbacks. */
/* Initialize a scripted effect's attribute block from a percentage of the global gauge, clear its state byte, then advance and dispatch its script callbacks. */ void initEffectAttrBlock(void *arg0) {
    u8 *effect;
    u8 *attrBlock;
    s32 animCtrl;
    s32 zero;
    u16 gauge;
    u8 *scriptPos;
    s32 *cmdTable;
    struct S_02025368 *gameStatus;

    effect = (u8 *)arg0;
    attrBlock = *(u8 **)(effect + 0x6C) + 4;
    animCtrl = *(s32 *)(effect + 0x38);
    gameStatus = &gGameStatus;
    ((struct B_6EC60 *)attrBlock)->p->f1 = 0;
    ((struct B_6EC60 *)attrBlock)->p->f2 = 2;
    ((struct B_6EC60 *)attrBlock)->p->f3 = 8;
    zero = 0;
    ((struct B_6EC60 *)attrBlock)->p->f4 = 0;
    ((struct B_6EC60 *)attrBlock)->p->f6 = 2;
    ((struct B_6EC60 *)attrBlock)->p->f8 = 2;
    ((struct B_6EC60 *)attrBlock)->p->fA = 0;
    ((struct B_6EC60 *)attrBlock)->p->fC = 0;
    gauge = gameStatus->v;
    ((struct B_6EC60 *)attrBlock)->p->fE = scalePercentSaturate16(gauge, 0x7E);
    ((struct B_6EC60 *)attrBlock)->p->f10 = animCtrl;
    ((struct B_6EC60 *)attrBlock)->p->f16 = 0xF;
    ((struct B_6EC60 *)attrBlock)->p->f18 = 0x10;
    *(u8 *)(effect + *(s16 *)(effect + 0x22) * 2 + 0x19) = zero;
    cmdTable = (s32 *)0x08671BB0;
    scriptPos = effect + 0x18;
    invokeScriptStep(scriptPos, effect + 0x22, *cmdTable);
    *(u8 *)(effect + *(s16 *)(effect + 0x22) * 2 + 0x19) += 1;
    scriptPos += *(s16 *)(effect + 0x22) * 2;
    sub_080C31E0(arg0, *(s32 *)(*(s32 *)(effect + 0x14) + *(u8 *)scriptPos * 4));
}
