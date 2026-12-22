extern u8 gMainWorkspace[];
extern s32 applyAreaSpecialBehavior(void *entity, void *sprite, void *vec);
extern void cullOffscreenEntity(void *entity, void *sprite);
extern void _call_via_r1(void *entity, s32 callback);

/* Per-frame update for an entity that moves under area special behavior:
 * applies the area effect to its position vector, releases the entity when
 * the area holds it, nudges the sprite and, unless the game is paused or in a
 * special mode, culls it once it leaves the screen. */
void updateAreaEntity(u8 *o)
{
    u8 *anchor;
    u8 *position;
    u8 *sprite;
    u8 *workspace;

    anchor = *(u8 **)(o + 0x6C);
    position = anchor + 4;
    sprite = *(u8 **)(o + 0x38);
    if (applyAreaSpecialBehavior(o, sprite, position) > 0) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }
    *(u32 *)(sprite + 0x14) += 0xFFFC0000;
    *(u32 *)(sprite + 0x18) += 192 << 12;
    workspace = gMainWorkspace;
    if (*(u32 *)(workspace + 0x14FC) != 0) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }
    if (*(u8 *)(workspace + 0x173A) == 28) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }
    if (*(u8 *)(workspace + 0x14ED) != 0) {
        goto body;
    }
    if (*(u32 *)(workspace + 0x10) != 0) {
        { _call_via_r1(o, *(s32 *)(o + 0x24)); return; }
    }

body:
    cullOffscreenEntity(o, sprite);
    return;


    _call_via_r1(o, *(s32 *)(o + 0x24));
}
