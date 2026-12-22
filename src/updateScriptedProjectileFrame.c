extern void advanceMotion(s32, s32);
extern void setPolarOffset(s32, s32, s32);
extern s32 setSpriteFacingToTarget(s32, s32);
extern s32 updateSteeringVelocityOnHeadingChange(s32, s32, s32, s32);
extern void setAnimationFrame(s32, s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern s16 gProjectileEffectIds[];
extern u32 gScriptCallbackTable;

/* One frame of a scripted projectile: integrate its heading-driven velocity,
 * add gravity, resolve a ground collision, and after a delay play an effect,
 * bounce, reset the script timer and dispatch the script callback. */
/* One frame of a scripted projectile: integrate its heading-driven velocity, add gravity, resolve a ground collision, and after a delay play an effect, bounce, reset the script timer and dispatch the script callback. */ void updateScriptedProjectileFrame(void *entity) {
    void *sprite;
    void *body;
    void *anim;
    void *extra;
    s32 collided;
    sprite = *(void**)((char*)entity + 0x38);
    body = *(void**)((char*)entity + 0x3C);
    anim = (void*)((char*)body + 0x34);
    extra = (void*)((char*)body + 0x48);
    advanceMotion(body, 0);
    *(s32*)((char*)extra+4) += 0x100;
    setPolarOffset(body, *(s32*)((char*)extra+4), 0x4000);
    *(s32*)((char*)body+0x14) += *(s32*)((char*)body+0x14) >> 2;
    collided = updateSteeringVelocityOnHeadingChange(sprite, anim, body, extra);
    setSpriteFacingToTarget(sprite, *(s32*)((char*)body+0x08));
    if (collided != 0) {
        if (*(u8*)((char*)entity + *(s16*)((char*)entity+0x22)*2 + 0x19) > 0xA0) {
            s16 effect = gProjectileEffectIds[*(u8*)((char*)entity+0x4C)];
            setAnimationFrame(sprite, anim, effect, 0);
            *(s32*)((char*)body+0x0C) += 0x10000;
            *(u8*)((char*)entity + *(s16*)((char*)entity+0x22)*2 + 0x19) = 0;
            {
                u32 *pd = &gScriptCallbackTable;
                invokeScriptStep((char*)entity+0x18, (char*)entity+0x22, *pd);
            }
        }
    }
}
