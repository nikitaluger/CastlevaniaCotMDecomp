extern void spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
extern u32 scaleByRandom(u32);
extern u32 nextRandomWord(void);
extern void spawnEffectWithFlags(s32, s32, u16);
extern u32 gTrigFuncTable;
extern u32 gScriptCmdCallbackTable;

typedef s32 (*trig_fn)(s32);
typedef void (*callback_t)(void *, void *);

#define STATE ((u8)(*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19)))

void bossRadialBurstUpdate(void *arg0) {
    u8 *self;
    u8 *gfx;
    u8 *body;
    u8 *motion;
    u32 i;
    u32 rnd;
    s32 scale;
    s32 x;
    s32 y;
    s32 angle;
    s32 val;
    u32 **trigSlot;
    u32 *msgPtr;

    self = arg0;
    gfx = *(u8 **)(self + 0x38);
    body = *(u8 **)(self + 0x3C);
    motion = body + 0x48;

    if (!(STATE & 2)) {
        *(u16 *)gfx = (*(u16 *)gfx & 0xFFF) | 0xE000;
    }
    if (!(STATE & 7)) {
        spawnJitteredParticles(2, 2, *(s32 *)(body + 8), *(s32 *)(body + 0xC) + 0x100000, 0x200000, 0x200000);
    }
    if (STATE == 0xF0) {
        u8 *cbArg1;
        u8 *cbArg2;
        i = 0;
        cbArg1 = self + 0x18;
        cbArg2 = self + 0x22;
        trigSlot = (u32 **)&gTrigFuncTable;
        do {
            scale = scaleByRandom(0x100000);
            rnd = nextRandomWord() & 0xFFFF;
            val = ((trig_fn)(*trigSlot))(rnd + 0x4000);
            scale >>= 8;
            x = *(s32 *)(body + 8) + (scale * (val >> 8));
            val = ((trig_fn)(*trigSlot))(rnd);
            y = *(s32 *)(body + 0xC) + (scale * (val >> 8));
            angle = rnd - 0x4001;
            if ((u32)angle <= 0x7FFE) {
                spawnEffectWithFlags(x, y, 0x18);
            } else {
                spawnEffectWithFlags(x, y, 8);
            }
            i++;
        } while (i <= 7);
        *(s32 *)(motion + 0x60) = 1;
        STATE = 0;
        msgPtr = &gScriptCmdCallbackTable;
        ((callback_t)(*msgPtr))(cbArg1, cbArg2);
    }
}
