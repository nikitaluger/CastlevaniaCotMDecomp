extern s32 findKindIndex(s32);
extern void sub_080C31E0(void *, s32);

struct SpriteKindInfo {
    u8 pad[2];
    s16 value;
    u8 rest[0x10];
};
extern struct SpriteKindInfo gSpriteKindTable[];

struct GameStateDisplay {
    u8 _0[0x18C2];
    u16 attrMask;
};
extern struct GameStateDisplay gMainWorkspace;

/* Initialize the work block of a sprite of the given kind: take the kind's
 * table value, copy the source position, clear the motion fields, resolve the
 * kind's attribute index, and build the sprite attribute word. Unknown kinds
 * are routed through the object's state handler instead. */
void initWorkStateForKind(void *self, s16 *attrOut, void *work, void *source, s32 kind) {
    u16 kindValue = (u16)kind;
    u32 zero;
    s16 kindId;
    s16 *positionTable;
    s32 attrIndex;
    s16 workIndex;
    s32 attr;
    s32 kindOffset;

    zero = 0;
    *(u16 *)((u8 *)work + 0x1C) = kindValue;
    kindId = (s16)kindValue;
    *(s32 *)((u8 *)work + 0x18) = gSpriteKindTable[kindId].value;
    positionTable = *(s16 **)((u8 *)source + 4);
    *(s32 *)((u8 *)work + 0x08) = (s32)positionTable[0] << 16;
    *(s32 *)((u8 *)work + 0x0C) = (s32)positionTable[1] << 16;
    *(s32 *)((u8 *)work + 0x10) = zero;
    *(s32 *)((u8 *)work + 0x14) = zero;
    *(s32 *)((u8 *)work + 0x2C) = zero;
    *(s16 *)((u8 *)work + 0x04) = zero;
    attrIndex = findKindIndex(*(s16 *)((u8 *)work + 0x1C));
    *(s16 *)((u8 *)work + 0x22) = attrIndex;
    if ((s32)(attrIndex << 16) < 0) {
        sub_080C31E0(self, *(s32 *)((u8 *)self + 0x24));
        return;
    }
    workIndex = *(s16 *)((u8 *)work + 0x22);
    attr = (workIndex << 6) + 0x200;
    kindOffset = attrIndex + 8;
    kindOffset <<= 12;
    attr = attr | kindOffset;
    *attrOut = attr;
    *attrOut = attr | gMainWorkspace.attrMask;
}
