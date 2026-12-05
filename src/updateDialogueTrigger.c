/* Dialogue trigger: when the entity is allowed to speak, plays a cue and starts
 * one of two message sequences, clearing a buffer with DMA for the second. */
extern s32 sub_08005E80(s32);
extern void sub_08007FE0(void);
extern s32 updateMenuCursor(void *, s32);
extern s32 sub_080103F0(u8);
extern void sub_080C31E8(void *, void *, s32, void *);
extern u8 gMainWorkspace[];
extern u8 gMenuState[];
extern volatile u32 D_040000D4[];
extern u32 gMenuScriptCallback;

struct D02021E90 { u8 pad[0x146C]; u16 flag; };
extern struct D02021E90 gCameraState;

struct A84C {
    u8 pad0[0x18];
    u32 msgArg0;
    u8 pad1[6];
    s16 msgIndex;
    u8 pad2[0x18];
    u32 dataPtr;
    u8 pad3[0x10];
    u8 id;
    u8 pad4[7];
    u8 flag58;
    u8 pad5[3];
    u8 flag5C;
};

/* Handles player interaction with a dialogue trigger entity, dispatching a menu script message when activated. */
void updateDialogueTrigger(struct A84C *entity) {
    struct A84C *entityCopy = entity;
    u8 *data = (u8 *)entity->dataPtr;
    s32 dmaFill;
    u8 *msgEntry;
    s32 cursorHandled = updateMenuCursor(entity, 0);
    if (cursorHandled == 0) {
        if (gCameraState.flag & 1) {
            s32 slotValid = sub_080103F0(entity->id);
            if (slotValid != 0) {
                sub_08005E80(0x15C);
                sub_08007FE0();
                gMainWorkspace[8] = entity->id;
                *(s32 *)gMenuState = 6;
                msgEntry = (u8 *)((s32)entity->msgIndex * 2 + (u32)entity);
                *(u8 *)(msgEntry + 0x17) = cursorHandled;
                {
                    u32 *scriptTable = &gMenuScriptCallback;
                    sub_080C31E8(&entity->msgArg0, &entity->msgIndex, 0x11, (void *)*scriptTable);
                }
            } else {
                sub_08005E80(0x157);
                entity->flag58 = 0;
                entity->flag5C = 0;
                dmaFill = slotValid;
                D_040000D4[0] = (u32)&dmaFill;
                D_040000D4[1] = (u32)data + 0x600;
                D_040000D4[2] = 0x85000002;
                (void)D_040000D4[2];
                *(u8 *)(data + 0x635) = 2;
                msgEntry = (u8 *)((s32)entity->msgIndex * 2 + (u32)entity);
                *(u8 *)(msgEntry + 0x17) = slotValid;
                {
                    u32 *scriptTable = &gMenuScriptCallback;
                    sub_080C31E8(&entity->msgArg0, &entity->msgIndex, 0x10, (void *)*scriptTable);
                }
            }
        }
    }
}
