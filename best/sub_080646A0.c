extern u8 gTilemapPages[];
extern u8 gMainWorkspace[];
extern u8 gActorResourceTable[];
extern u8 gEnemyParamTable[];
extern void (*gScriptStepCallbacks[])(void *, void *, u32);

s32 stepDelayTimer(void *, s32);
s32 getMapTileAttribute(s32, s32, s32);
s32 syncViewPosition(struct AttachedEffectEntity *, u8 *);
void resetActionResultState(void *,  void *);
void *spawnKind2CEntity(void *, u32, s32, s32);
void sub_0806AB04(void *, void *, void *, void *);
void setEntityForm(void *, void *, s32);
void loadActorDefinition(void *, s32);
void sub_0806A884(void *, void *);
u16 selectTileActionStep(s32, s32, void *, void *);
u16 sub_0806BCD8(void *, void *, void *, void *);
void sub_0806C6B0(void *, void *, void *, void *);

void sub_080646A0(struct AttachedEffectEntity *arg0)
{
    u8 *p;
    u8 *a;
    u8 *w;
    
    s32 n;
    s32 attr;
    s32 step;
    u8 *temp;

    p = arg0->parts;
    a = p + 4;
    w = (u8 *)arg0->spriteState;

    if (syncViewPosition(arg0, a) != 0)
        return;

    do { resetActionResultState(arg0,  w); } while (0);

    *(s32 *)(a + 0x6C) = *(s32 *)(a + 0x6C) + 1;
    if ((*(s32 *)(a + 0x6C) & 3) == 0)
        spawnKind2CEntity(arg0, 7, *(s32 *)(p + 4), *(s32 *)(a + 4));

    step = 1;
    attr = getMapTileAttribute((s32)(gTilemapPages + (gMainWorkspace[0x18A8] << 6)),
                               *(s32 *)(p + 4), *(s32 *)(a + 4) + 0x10000);
    attr = 0x3F & attr;
    if (!(*(u16 *)(w + 2) & 0x10)) {
        if (attr == 2 || attr == 0x12)
            step = 4;
    } else if (attr == 3 || attr == 0x13) {
        step = 4;
    }

    n = *(s32 *)(a + 8);
    if (n >= 0) {
        temp = (void *)(gEnemyParamTable); temp = (void *)((char *)temp + (s32)(0x4C));
        n += *(s32 *)(temp + 0x58 * *(s32 *)(a + 0x44)) * step;
        *(s32 *)(a + 8) = n;
        if (n < 0)
            *(s32 *)(a + 8) = 0;
    } else {
        n += -*(s32 *)(gEnemyParamTable + 0x4C + 0x58 * *(s32 *)(a + 0x44)) * step;
        *(s32 *)(a + 8) = n;
        if (n > 0)
            *(s32 *)(a + 8) = 0;
    }

    sub_0806AB04(arg0, w, a, a);

    attr = getMapTileAttribute((s32)(gTilemapPages + (gMainWorkspace[0x18A8] << 6)),
                               *(s32 *)(a + 0), *(s32 *)(a + 4) + 0x10000);
    attr &= 0x3F;
    if (*(u16 *)(w + 2) & 0x10) {
        if (attr == 2 || attr == 0x12) {
            *(s32 *)(a + 0x30) = *(s32 *)(gActorResourceTable + 0x1DC);
            loadActorDefinition(a, 0x17);
        } else {
            *(s32 *)(a + 0x30) = *(s32 *)(gActorResourceTable + 0x1C8);
            loadActorDefinition(a, 0x16);
        }
    } else {
        if (attr == 3 || attr == 0x13) {
            *(s32 *)(a + 0x30) = *(s32 *)(gActorResourceTable + 0x1DC);
            loadActorDefinition(a, 0x17);
        } else {
            *(s32 *)(a + 0x30) = *(s32 *)(gActorResourceTable + 0x1C8);
            loadActorDefinition(a, 0x16);
        }
    }

    if (*(s32 *)(a + 0x40) == 0) {
        setEntityForm(w, a, 0x10);
        ((u8 *)arg0)[0x19 + arg0->animIndex * 2] = 0;
        gScriptStepCallbacks[0](arg0->_18, &arg0->animIndex, 3);
    }

    sub_0806A884(w, a);

    p = a + 0x28;
    n = stepDelayTimer(p, w);
    if (n == 0) {
        *(s32 *)(a + 8) = n;
        spawnKind2CEntity(arg0, 4, *(s32 *)(a + 0), *(s32 *)(a + 4));
        ((u8 *)arg0)[0x19 + arg0->animIndex * 2] = 0;
        gScriptStepCallbacks[0]((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22,
                                selectTileActionStep(arg0, w, a, a));
    }

    *(u32 *)(a + 0xC4) = sub_0806BCD8(arg0, w, a, a);
    if (*(u32 *)(a + 0xC4) != 0) {
        stepDelayTimer(p, w);
        ((u8 *)arg0)[0x19 + arg0->animIndex * 2] = 0;
        gScriptStepCallbacks[0](arg0->_18, &arg0->animIndex, *(u32 *)(a + 0xC4));
    }

    sub_0806C6B0(arg0, w, a, a);
}
