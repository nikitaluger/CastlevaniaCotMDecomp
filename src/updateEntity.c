s32 checkActorViewBounds(void *, void *);
s32 hitTestEntities(void *);
void sub_08005E80(s32);
s32 sub_08013B5C(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 sub_080C31E0(s32, s32);
void startScriptStep(void *, void *, u32);

extern u32 gScriptCmdCallbackTable;
extern u32 D_0866E0D8;

struct ObjFlag { u16 flag; };

/* Updates a scripted entity: if off-screen, runs an alternate command; otherwise checks hit/collision flags to trigger an effect, advances its script when appropriate, then syncs the sprite to world position. */
void updateEntity(void *entity) {
    u8 *entityBytes = (u8 *)entity;
    void *spriteObject = *(void **)(entityBytes + 0x38);
    void *workState = *(void **)(entityBytes + 0x3C);

    if (checkActorViewBounds(spriteObject, workState) == 1) {
        sub_080C31E0((s32)entity, *(s32 *)(entityBytes + 0x24));
        return;
    }

    if (hitTestEntities(*(void **)((u8 *)workState + 0x28)) != 0) {
        ((struct ObjFlag *)workState)->flag |= 1;
    }
    if (*(u16 *)(*(u8 **)((u8 *)workState + 0x28) + 0x14) & 1) {
        ((struct ObjFlag *)workState)->flag |= 1;
    }

    if (((struct ObjFlag *)workState)->flag & 1) {
        u32 *timerCallbacks;
        u8 *scriptBase;
        u8 cmd;
        s32 scriptOffset;
        sub_08005E80(0x189);
        {
            u8 *scriptStep;
            scriptStep = (u8 *)((u32)(*(s16 *)(entityBytes + 0x22)) * 2 + (u32)entityBytes);
            *(u8 *)(scriptStep + 0x19) = 0;
        }
        timerCallbacks = &gScriptCmdCallbackTable;
        scriptBase = entityBytes + 0x18;
        startScriptStep(scriptBase, entityBytes + 0x22, *timerCallbacks);
        {
            u8 *scriptStep;
            scriptStep = (u8 *)((u32)(*(s16 *)(entityBytes + 0x22)) * 2 + (u32)entityBytes);
            *(u8 *)(scriptStep + 0x19) = *(u8 *)(scriptStep + 0x19) + 1;
        }
        scriptOffset = (s32)(s16)(*(s16 *)(entityBytes + 0x22)) * 2;
        scriptBase += scriptOffset;
        cmd = *scriptBase;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(cmd * 4) + *(u32 *)(entityBytes + 0x14)));
        return;
    }

    if (sub_08013B5C(spriteObject, workState) == 0) {
        u8 *scriptBase;
        u8 cmd;
        s32 scriptOffset;
        *(u32 *)(entityBytes + 0x14) = (u32)&D_0866E0D8;
        *(u16 *)(entityBytes + 0x22) = *(u16 *)(entityBytes + 0x22) + 1;
        {
            u8 *scriptStep;
            scriptStep = (u8 *)((u32)(*(s16 *)(entityBytes + 0x22)) * 2 + (u32)entityBytes);
            *(u8 *)(scriptStep + 0x19) = *(u8 *)(scriptStep + 0x19) + 1;
        }
        scriptOffset = (s32)(s16)(*(s16 *)(entityBytes + 0x22)) * 2;
        scriptBase = entityBytes;
        scriptBase += 0x18;
        scriptBase += scriptOffset;
        cmd = *scriptBase;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(cmd * 4) + *(u32 *)(entityBytes + 0x14)));
        *(u16 *)(entityBytes + 0x22) = *(u16 *)(entityBytes + 0x22) - 1;
    }
    syncSpriteToWorldPosition(entity, spriteObject);
}
