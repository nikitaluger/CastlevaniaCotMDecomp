s32 copyPoseAttrs(void *, void *);
s32 sub_080C31E0(s32, void *);
extern void *gTrigFuncTable;
extern u8 gPairedEffectLayerAttrs[];

struct B { u8 pad[8]; u16 angle; };

/* Position a projectile from its parameter block (using trig lookups when
 * requested), copy the angle-indexed graphics parameters into its sprite
 * state, and store the resulting coordinates into the target object. */
/**
 * Positions a projectile from its parameter block, optionally using trig offsets, copies the
 * angle-indexed graphics attributes, and stores the resulting coordinates on the actor.
 */
void initProjectilePositionFromParams(void *actor, void *poseState, void *body, void *params)
{
    u32 *actorWords = (u32 *)actor;
    u16 *poseWords = (u16 *)poseState;
    u32 *bodyWords = (u32 *)body;
    u32 *paramWords = (u32 *)params;
    void **trigTable;
    s32 attrIndex;
    void *gfxState;

    ((struct B *)poseState)->angle = (u16)paramWords[3];
    if (*(u8 *)paramWords != 0)
    {
        trigTable = &gTrigFuncTable;
        bodyWords[2] = paramWords[1] - (sub_080C31E0(paramWords[3] + 0x4000, *trigTable) << 4);
        bodyWords[3] = paramWords[2] + (sub_080C31E0(paramWords[3], *trigTable) << 4);
    }
    else
    {
        bodyWords[2] = paramWords[1];
        bodyWords[3] = paramWords[2];
    }
    gfxState = (void *)bodyWords[10];
    attrIndex = (s32)(((u32)poseWords[4] + 0x800) & 0xFFFF);
    copyPoseAttrs(gfxState, gPairedEffectLayerAttrs + ((attrIndex >> 12) * 8));
    actorWords[0x17] = bodyWords[2];
    actorWords[0x1B] = bodyWords[3];
    actorWords[0x1F] = paramWords[3];
}
