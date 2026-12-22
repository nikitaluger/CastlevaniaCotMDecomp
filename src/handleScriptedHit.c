struct S_02025FF0 { u8 _[0x18C2]; u16 flag; };
extern struct S_02025FF0 gMainWorkspace;
s32 setAnimationFrame(void *, s32, s32, s32);
s32 signOf(s32);
s32 hitTestEntities(void *);
s32 spawnEffectAt(s32, s32, s32);
void invokeScriptStep(void *, void *, s32);

/* When the scripted entity lands a hit, play the hit effect, set its hit
 * graphic and facing flag, clear the script timer and dispatch the callback. */
/* When the scripted entity lands a hit, play the hit effect, set its hit graphic and facing flag, clear the script timer and dispatch the callback. */ void handleScriptedHit(void *entity) {
    void *sprite;
    void *body;
    void *anim;
    void *extra;
    u8 zero;
    s32 side;
    sprite = *(void **)((u8 *)entity + 0x38);
    body = *(void **)((u8 *)entity + 0x3C);
    anim = (void *)((s32)body + 0x34);
    extra = (void *)(0x48 + (s32)body);
    *(u8 *)((u8 *)*(void **)((u8 *)body + 0x28) + 1) = 4;
    setAnimationFrame(sprite, (void *)anim, 0, 1);
    if (hitTestEntities(*(void **)((u8 *)body + 0x28)) != 0) {
        setAnimationFrame(sprite, (void *)anim, 4, 0);
        spawnEffectAt(*(s32 *)((u8 *)body + 8), *(s32 *)((u8 *)body + 0xC), 0xD);
        *(u16 *)((u8 *)sprite + 0) = *(u16 *)((u8 *)sprite + 0) | gMainWorkspace.flag;
        *(s32 *)((u8 *)sprite + 0x1C) = 0x8000000A;
        side = signOf(*(s32 *)((u8 *)body + 8));
        *(u16 *)((u8 *)sprite + 2) = side > 0
            ? (*(u16 *)((u8 *)sprite + 2) | 0x10)
            : (*(u16 *)((u8 *)sprite + 2) & 0xFFEF);
        zero = 0;
        *(u16 *)((u8 *)extra + 6) = 0x1E;
        *(u8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22)) * 2 + 0x19) = zero;
        {
            s32 *nv = (s32 *)0x08671BB0;
            invokeScriptStep(entity + 0x18, entity + 0x22, *nv);
        }
    }
}
