extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Typed views of status fields in the linked work object. */
struct WorkFlags { u8 pad[0xEC]; u16 spriteFlags; };
struct WorkState { u8 pad[0xEE]; u8 subState; };
struct WorkMode  { u8 pad[0xEF]; u8 mode; };
struct WorkValue { u8 pad[0x114]; u32 value; };

/**
 * Actor script step: initialises the linked work object's state fields (copying
 * one sprite attribute bit), clears its auxiliary fields, then advances the
 * script and dispatches the callback selected by the animation state.
 */
void beginActorScriptStep(void *arg0) {
    u8 *actor = (u8 *)arg0;
    u8 *sprite = *(u8 **)(actor + 0x38);
    u8 *work = *(u8 **)(actor + 0x3C);
    s32 *animTable;
    u8 frame;
    ((struct WorkState *)work)->subState = 0;
    ((struct WorkMode *)work)->mode = 2;
    frame = 0;
    ((struct WorkFlags *)work)->spriteFlags = *(u16 *)(sprite + 2) & 0x10;
    ((struct WorkValue *)work)->value = 0x60;
    {
        u8 *field = work + 0x148;
        *(u8 *)field = frame;
        field -= 0x20;
        *(s32 *)field = 0;
        field += 4;
        *(s32 *)field = 0;
        field += 8;
        *(s32 *)field = 0;
    }
    *(u8 *)(actor + (s32)*(s16 *)(actor + 0x22) * 2 + 0x19) = frame;
    animTable = (s32 *)0x08671BB0;
    work = actor;
    work += 0x18;
    invokeScriptStep(work, actor + 0x22, *animTable);
    *(u8 *)(actor + (s32)*(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
    work += (s32)*(s16 *)(actor + 0x22) * 2;
    sub_080C31E0(actor, *(void **)((u8 *)*(u32 *)(actor + 0x14) + *(u8 *)work * 4));
}
