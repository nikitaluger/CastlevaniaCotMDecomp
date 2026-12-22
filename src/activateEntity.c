struct FlagInfo { u8 pad0[8]; u16 flagId; };
struct Controller { u16 flags; u16 pad2; struct FlagInfo *info; };
struct Entity {
    u8 pad0[0x24];
    void *callback;
    u8 pad28[0xAC - 0x28];
    struct Controller *controller;
};

extern void setGameStatusBit(u16);
extern void uploadGraphicAndSetupScene(s32, s32);
extern void sub_08005E80(s32);
extern void sub_080C31E0(void *, void *);

/* Set a flag on the entity's controller and record the flag id in the global
 * bitfield, then adjust the +0x38F counter: each of the three adjacent slots
 * at +0x306..+0x308 holding 0x0B adds one, but only store a new value while
 * the total stays <= 0x62. Finally trigger effects and fire the callback. */
/**
 * Sets the entity controller's flag and game status bit, bumps the status counter when the three
 * adjacent status slots are active (capped at 0x62), plays the activation sound and dispatches the
 * entity's callback.
 */
void activateEntity(struct Entity *entity)
{
    struct Controller *controllerState;
    u8 *status;
    u8 *statusCounter;
    s32 count;
    s32 nextCount;

    status = (u8 *)0x02025368;
    controllerState = entity->controller;
    controllerState->flags |= 4;
    setGameStatusBit(controllerState->info->flagId);

    statusCounter = status + 0x38F;
    count = *statusCounter;
    nextCount = count;
    if (*(status + 0x306) == 0x0B) {
        nextCount = (u8)(count + 1);
    }
    if (*(status + 0x307) == 0x0B) {
        nextCount = (u8)(nextCount + 1);
    }
    if (*(status + 0x308) == 0x0B) {
        nextCount = (u8)(nextCount + 1);
    }
    if ((u32)nextCount <= 0x62) {
        *statusCounter = count + 1;
    }

    uploadGraphicAndSetupScene(1, 0x0B);
    sub_08005E80(0x77);
    sub_080C31E0(entity, entity->callback);
}
