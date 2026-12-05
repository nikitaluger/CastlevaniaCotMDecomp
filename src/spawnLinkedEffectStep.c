extern void stepAnimationTrack(void *, void *);
extern void advanceMotion(void *, s32);
extern void *spawnBudgetedEffect(s32, s32);
extern s32 _call_via_r1(void *, s32);
struct S_02025FF0_1870
{
  u8 _0[0x1870];
  void *mgr;
};
extern struct S_02025FF0_1870 gMainWorkspace;

/* Advances motion and animates the sprite; once, for sprite types 0x49/0x52/
 * 0x5A, spawns a linked 0xF1 effect object copying this entity's state and
 * links it into the global manager list; when not despawned and animArg bit 2
 * is set, invokes the handler at obj+0x24. */
void spawnLinkedEffectStep(u8 *actor)
{
    u8 *sprite;
    u8 *work;
    u8 *animArg;
    u8 *control;

    sprite = *((u8 **) (actor + 0x38));
    work = *((u8 **) (actor + 0x3C));
    animArg = work + 0x34;
    control = work + 0x48;
    advanceMotion(work, 0);
    stepAnimationTrack(sprite, animArg);
    if (*((u8 *) (actor + 0x84)) != 0)
    {
        return;
    }
    if (*((u8 *) control) == 0)
    {
        u16 spriteId = *((u16 *) (sprite + 0x28));
        if (((spriteId == 0x49) || (spriteId == 0x52)) || (spriteId == 0x5A))
        {
            void *spawned;
            u8 zero = 0;
            s32 flag;
            u8 *p;
            s8 *p80;
            int value;

            flag = 1;
            *((u8 *) control) = flag;
            spawned = spawnBudgetedEffect((s32) gMainWorkspace.mgr, 0xF1);
            if (spawned != 0)
            {
                value = *((u8 *) (actor + 0x4C));
                *((u8 *) (((u8 *) spawned) + 0x4C)) = value;
                *((s32 *) (((u8 *) spawned) + 0x5C)) = *((s32 *) (work + 8));
                *((s32 *) (((u8 *) spawned) + 0x6C)) = *((s32 *) (work + 0x0C));
                value = *((u8 *) (actor + 0x7C));
                p = ((u8 *) spawned) + 0x7C;
                *p = value;
                p += 8;
                *p = flag;
                value = *((u8 *) (actor + 0x80));
                p80 = (s8 *) spawned;
                p80 += 0x80;
                *p80 = value;
            }
            *((u8 *) ((*((u8 **) (work + 0x28))) + 1)) = zero;
            *((u8 *) ((*((u8 **) ((*((u8 **) (actor + 0x28))) + 0x30))) + 0x84)) = zero;
            *((u32 *) ((*((u8 **) ((*((u8 **) (actor + 0x28))) + 0x30))) + 0x2C)) = 0;
            {
                u8 *unused;
                *((u32 *) (actor + 0x2C)) = *((u32 *) (((u8 *) gMainWorkspace.mgr) + 0x30));
                *((u32 *) (((u8 *) gMainWorkspace.mgr) + 0x30)) = (u32) actor;
            }
            *((u32 *) (actor + 0x28)) = (u32) gMainWorkspace.mgr;
            *((u32 *) (actor + 0x30)) = 0;
        }
    }
    if (*((u8 *) (actor + 0x84)) == 0)
    {
        if (*((u8 *) animArg) & 2)
        {
            _call_via_r1(actor, *((s32 *) (actor + 0x24)));
        }
    }
}
