/* sub_080637E4: per-frame actor state machine.  Handles the two map-interaction
 * flag bits (0x10 set/clear on the context word), the tile-attribute probes that
 * select the "form" transition, and the delayed-step tail. */
extern s32 syncViewPosition(u8 *, u8 *);
extern void resetActionResultState(void *, u8 *, u8 *, u8 *);
extern s32 tryActorInteraction(void *, u8 *, u8 *, u8 *);
extern s32 getTileAttrAtPos(u8 *, s32, s32);
extern void setEntityForm(u8 *, u8 *, s32);
extern s32 stepDelayTimer(u8 *, u8 *);
extern s32 sub_0806AB04(void *, u8 *, u8 *, u8 *);
extern void sub_0806A884(u8 *, u8 *);
extern s32 sub_0806BCD8(void *, u8 *, u8 *, u8 *);
extern void sub_0806C6B0(void *, u8 *, u8 *, u8 *);
extern void playSound(s32);
extern void sub_080C31E8(void *, s32, s32, s32);

extern u8 gTilemapPages[];
extern u8 gLiveMapIndex;
extern u8 gEnemyParamTable[];
extern u8 gScriptStepCallbacks[];

struct MainWorkspaceFields {
    u8 _0[0x24];
    u32 f24;
    u16 f28;
    u16 f2A;
};
extern struct MainWorkspaceFields gMainWorkspace;

struct CameraScrollFields {
    u8 _0[0x146C];
    u16 f146C;
    u16 f146E;
};
extern struct CameraScrollFields gCameraState;

struct GameStatusFields {
    u8 _0[0x2E0];
    u16 f2E0;
    u8 _2E2[0x3BE - 0x2E2];
    u16 f3BE;
};
extern struct GameStatusFields gGameStatus;

typedef struct
{
    u8 pad0[0x48];
    s32 m48[16][22];
} View_gEnemyParamTable;
void sub_080637E4(void *obj_)
{
    u8 *obj;
    u8 *st;
    u8 *pos;
    u8 *ctx;
    u16 mask;
    u16 attr;
    s32 param;
    u8 *sum;
    

    obj = (u8 *)obj_;
    sum = obj + 0x6C;
    st = (u8 *)(*(u32 *)sum + 4);
    ctx = *(u8 **)(obj + 0x38);
    pos = st;

    if (syncViewPosition(pos, pos) != 0) return;
    resetActionResultState(obj, ctx, pos, pos);

    if (gMainWorkspace.f24 != 0) {
        if ((gMainWorkspace.f2A & 0x10) != 0) goto clearBit;
        goto skipClear;
    } else {
        if ((gCameraState.f146E & 0x10) == 0) goto skipClear;
    }
clearBit:
    if ((*(u16 *)(ctx + 2) & 0x10) != 0) {
        *(u16 *)(ctx + 2) &= 0xFFEF;
    }
skipClear:
    if (gMainWorkspace.f24 != 0) {
        if ((gMainWorkspace.f2A & 0x20) != 0) goto setBit;
        goto skipSet;
    } else {
        if ((gCameraState.f146E & 0x20) == 0) goto skipSet;
    }
setBit:
    if ((*(u16 *)(ctx + 2) & 0x10) == 0) {
        *(u16 *)(ctx + 2) |= 0x10;
    }
skipSet:
    if (tryActorInteraction(obj, ctx, st, pos) != 0) goto tail;

    if (gMainWorkspace.f24 != 0) {
        mask = gMainWorkspace.f2A;
    } else {
        mask = gCameraState.f146E;
    }
    if ((mask & 0x80) == 0) {
        if ((getTileAttrAtPos((u8 *)(gTilemapPages + gLiveMapIndex * 64),
                              *(s32 *)(pos + 0),
                              *(s32 *)(pos + 4) + 0x10000) & 0x4000) != 0) goto probe2;
        if ((getTileAttrAtPos((u8 *)(gTilemapPages + gLiveMapIndex * 64),
                              *(s32 *)(pos + 0) - *(s32 *)(st + 0x38),
                              *(s32 *)(pos + 4) + 0x10000) & 0x4000) != 0) goto probe2;
        attr = getTileAttrAtPos((u8 *)(gTilemapPages + gLiveMapIndex * 64),
                                *(s32 *)(pos + 0) + *(s32 *)(st + 0x38),
                                *(s32 *)(pos + 4) + 0x10000) & 0x4000;
        if (attr != 0) goto probe2;
        setEntityForm(ctx, st, 6);
        *(s32 *)(st + 0x40) = 1;
        sum = obj + 0x22;
        *(u8 *)(obj + 2 * *(s16 *)sum + 0x19) = (u8)attr;
        sub_080C31E8(obj + 0x18, (s32)(obj + 0x22), 4, *(s32 *)gScriptStepCallbacks);
        goto tail;
    }

probe2:
    if (gMainWorkspace.f24 != 0) {
        if ((gMainWorkspace.f28 & gGameStatus.f3BE) != 0) goto probe;
        goto tail;
    } else {
        if ((gCameraState.f146C & gGameStatus.f3BE) != 0) goto probe;
        goto tail;
    }
probe:

    if ((getTileAttrAtPos((u8 *)(gTilemapPages + gLiveMapIndex * 64),
                          *(s32 *)(pos + 0),
                          *(s32 *)(pos + 4) + 0x10000) & 0x1000) != 0) goto hit;
    if ((getTileAttrAtPos((u8 *)(gTilemapPages + gLiveMapIndex * 64),
                          *(s32 *)(pos + 0) - *(s32 *)(st + 0x38),
                          *(s32 *)(pos + 4) + 0x10000) & 0x1000) != 0) goto hit;
    if ((getTileAttrAtPos((u8 *)(gTilemapPages + gLiveMapIndex * 64),
                          *(s32 *)(pos + 0) + *(s32 *)(st + 0x38),
                          *(s32 *)(pos + 4) + 0x10000) & 0x1000) != 0) goto hit;
    param = *(u16 *)(st + 0xCE); attr = param & 0x400;
    if (attr != 0) goto hit;

    *(s32 *)(pos + 4) += 0x40000;
    *(s32 *)(st + 0x40) = (s32)attr;
    *(s32 *)(st + 0x4C) = 1;
    setEntityForm(ctx, st, 16);
    *(u8 *)(obj + 2 * *(s16 *)(obj + 0x22) + 0x19) = (u8)attr;
    sub_080C31E8(obj + 0x18, (s32)(obj + 0x22), 3, *(s32 *)gScriptStepCallbacks);
    goto tail;

hit:
    param = ((View_gEnemyParamTable *) gEnemyParamTable)->m48[*(u32 *)(st + 0x44)][0];
    if ((*(u16 *)(ctx + 2) & 0x10) != 0) param = -param;
    *(s32 *)(pos + 8) = param;
    *(s32 *)(st + 0x6C) = 0;
    setEntityForm(ctx, st, 22);
    *(u16 *)(*(u32 *)(st + 0x130) + 0xE) = gGameStatus.f2E0;
    playSound(0x78);
    *(u8 *)(obj + 2 * *(s16 *)(obj + 0x22) + 0x19) = 0;
    sub_080C31E8(obj + 0x18, (s32)(obj + 0x22), 15, *(s32 *)gScriptStepCallbacks);
    goto tail;

tail:
    sub_0806AB04(obj, ctx, st, pos);
    if ((*(s32 *)(st + 0x40) == 0) && (*(s32 *)(st + 0x4C) == 0) &&
        (*(u8 *)(obj + 0x18) == 8)) {
        setEntityForm(ctx, st, 16);
        *(u8 *)(obj + 2 * *(s16 *)(obj + 0x22) + 0x19) = 0;
        sub_080C31E8(obj + 0x18, (s32)(obj + 0x22), 3, *(s32 *)gScriptStepCallbacks);
    }
    if (stepDelayTimer(st + 0x28, ctx) == 0) {
        setEntityForm(ctx, st, 5);
        stepDelayTimer(st + 0x28, ctx);
    }
    sub_0806A884(ctx, pos);
    param = sub_0806BCD8(obj, ctx, st, pos);
    *(s32 *)(st + 0xC4) = (u16)param;
    if (*(s32 *)(st + 0xC4) != 0) {
        stepDelayTimer(st + 0x28, ctx);
        *(u8 *)(obj + 2 * *(s16 *)(obj + 0x22) + 0x19) = 0;
        sub_080C31E8(obj + 0x18, (s32)(obj + 0x22), *(s32 *)(st + 0xC4),
                     *(s32 *)gScriptStepCallbacks);
    }
    sub_0806C6B0(obj, ctx, st, pos);
}
