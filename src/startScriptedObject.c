struct GameStateDisplay {
    u8 _0[0x18C2];
    u16 attrMask;
};
extern struct GameStateDisplay gMainWorkspace;

extern u32 gScriptCallbackTable[];

/* Start a scripted effect object: reserve its work slot, allocate the sprite,
 * seed the sprite attributes, reset the script timer, run the setup callback
 * and dispatch the first script command. If a slot or sprite allocation
 * fails, run the object's cleanup callback instead. */
void startScriptedObject(void *arg0)
{
    u8 *self = (u8 *)arg0;
    void *sprite;

    if (allocWorkSlot(arg0, 0, 0x3C, 3) == 0)
    {
        _call_via_r1(arg0, *(s32 *)(self + 0x24));
        return;
    }

    sprite = allocSpriteObject();
    if (sprite == 0)
    {
        _call_via_r1(arg0, *(s32 *)(self + 0x24));
        return;
    }

    *(void **)(self + 0x38) = sprite;
    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000006;
    {
        u16 attrMask = gMainWorkspace.attrMask;
        u32 zero = 0;
        *(u16 *)sprite = attrMask;

        {
            s32 scriptIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + scriptIndex * 2 + 0x19) = zero;
        }
    }

    {
        const u32 *callbackTable = gScriptCallbackTable;
        u8 *cmdPtr = self + 0x18;
        invokeScriptStep(cmdPtr, self + 0x22, *callbackTable);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        cmdPtr = cmdPtr + *(s16 *)(self + 0x22) * 2;
        _call_via_r1(arg0, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)cmdPtr * 4));
    }
}
