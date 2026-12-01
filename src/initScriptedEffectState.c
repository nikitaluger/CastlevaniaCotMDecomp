struct ScriptedEffectPhase1Work {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u8 _24[0x38 - 0x24];
    u8 optionMask;
    u8 _39[3];
    u8 f3C;
    u8 _3D;
    u8 f3E;
};

struct ScriptedEffectPhase1Entity {
    u8 _0[2];
    u16 flags;
    u8 _04[0x14 - 0x04];
    void *updateCallback;
    u8 _18[0x22 - 0x18];
    u16 scriptStep;
    void *onAllocFail;
    u8 _28[0x38 - 0x28];
    void *sprite;
    struct ScriptedEffectPhase1Work *work0;
    u8 _40[0x6C - 0x40];
    void *work3;
};

struct EffectAngleTable {
    u8 _0[0x1460];
    s8 angle1460;
    u8 _1461;
    s8 angle1462;
    u8 _1463;
    s8 angle1464;
    u8 _1465;
    s8 angle1466;
    u8 _1467;
    s8 angle1468;
    s8 angle1469;
    s8 angle146A;
};
extern struct EffectAngleTable gCameraState;
extern vu32 D_040000D4[];

extern void allocWorkSlot(void *, s32, s32, s32);
extern void buildScriptedEffectOptionMask(void *);
extern void sub_080C31E0(void *, void *);
extern void updateScriptedEffectState(void);

/* Initializes a scripted effect entity: sets a palette DMA seed, allocates
 * work slot 3, seeds the effect work state from the entity base, publishes
 * angle bytes to the shared angle table, then installs the phase-1 update. */
void initScriptedEffectState(struct ScriptedEffectPhase1Entity *entity) {
    u16 scaleValue = 0x7FFF;
    struct ScriptedEffectPhase1Work *fx;
    struct EffectAngleTable *angleTable;
    s32 zero;
    s32 angle;

    D_040000D4[0] = (u32)&scaleValue;
    D_040000D4[1] = 0x05000000;
    D_040000D4[2] = 0x80000001;
    (void)D_040000D4[2];

    allocWorkSlot(entity, 0, 0x40, 3);

    fx = entity->work3;
    if (fx == NULL) {
        sub_080C31E0(entity, entity->onAllocFail);
        return;
    }

    fx->f00 = (u32)entity->work0;
    fx->f08 = (u32)entity->work0;
    fx->f04 = (u32)entity->work0;
    fx->f10 = (u32)entity->work0 + 0x10000;
    fx->f0C = (u32)entity->work0 + 0x10000;
    fx->f14 = 0x4F0000;
    zero = 0;
    fx->f18 = zero;
    fx->f1C = 0x510000;
    fx->f20 = 0xA00000;
    fx->f3C = 1;
    fx->f3E = 1;
    buildScriptedEffectOptionMask(fx);

    angleTable = &gCameraState;
    angle = *(s16 *)((u8 *)fx + 0x06);
    angleTable->angle1460 = (s8)angle;
    angle = *(s16 *)((u8 *)fx + 0x16);
    angleTable->angle1464 = (s8)angle;
    angle = *(s16 *)((u8 *)fx + 0x0E);
    angleTable->angle1462 = (s8)angle;
    angle = *(s16 *)((u8 *)fx + 0x1E);
    angleTable->angle1466 = (s8)angle;
    angleTable->angle1468 = 0x31;
    angleTable->angle1469 = 0x31;
    angleTable->angle146A = fx->optionMask;

    entity->flags = 0x800 | entity->flags;
    entity->scriptStep = zero;
    entity->updateCallback = updateScriptedEffectState;
}
