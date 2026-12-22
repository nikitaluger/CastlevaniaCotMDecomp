extern void _call_via_r3(void *a, void *b, s32 c, void *d);
extern void _call_via_r1(void *a, void *b);
extern s32 gScriptEventCallbackTable[];

/* Starts the entity's effect once its timer passes the limit, then switches
 * to the enemy behavior table and runs one step of it for the current script
 * index. */
void runEnemyScriptStep(u8 *self)
{
    u8 *entity = *(u8 **)(self + 0x3C);
    u8 *state = entity + 0x48;
    u8 *started = entity + 0x8A;
    u8 startedValue = *started;

    if (startedValue == 0) {
        s16 limit = *(s16 *)(state + 0x2C);
        if (*(s32 *)(entity + 0x18) <= limit) {
            s16 scriptIndex;
            *started = 1;
            scriptIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + scriptIndex * 2 + 0x1B) = startedValue;
            {
                s32 *pEffectFunc = gScriptEventCallbackTable;
                _call_via_r3(self + 0x18, self + 0x22, 8, (void *)*pEffectFunc);
            }
        }
    }

    *(u32 *)(self + 0x14) = 0x0866FCAC;
    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;

    {
        s16 scriptIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + scriptIndex * 2 + 0x19) = *(u8 *)(self + scriptIndex * 2 + 0x19) + 1;
    }
    {
        s16 scriptIndex = *(s16 *)(self + 0x22);
        s32 off = scriptIndex * 2;
        u8 *base = self + 0x18;
        _call_via_r1(self, *(void **)(*(u8 **)(self + 0x14) + *(u8 *)(base + off) * 4));
    }

    *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
}
