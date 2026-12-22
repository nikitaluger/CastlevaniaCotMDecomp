extern u32 D_0866FDEC[];
void advanceAnimTrackByDelta(void *, void *, u32);
void advanceMotion(void *, s32);

/* Look up an id from the action object's data; when it is 11 or 12 set the
 * target's +0x10 velocity to +2.0 or -2.0 depending on a flag in the source,
 * otherwise clear it. Then update the target's accumulated motion and return
 * the action's flag bits. */
/**
 * Advances an actor's animation track by the per-context delta, then applies horizontal velocity from
 * the current animation direction: directions 11 and 12 set vx to +2.0 or -2.0 depending on the
 * sprite's facing flag, anything else clears it. Finally integrates the motion object and returns the
 * animation action flag (bit 1).
 */
u8 updateAnimationMotion(void *sprite, void *motion, void *animInfo, void *params)
{
    u32 table;
    u32 direction;
    u32 vx;
    s32 minDirection = 0x0B;
    advanceAnimTrackByDelta(sprite, animInfo, D_0866FDEC[((u8 *)params)[0x16]]);
    table = *(u32 *)((u8 *)animInfo + 8);
    direction = *(s16 *)((u8 *)animInfo + 0x0E);
    direction += ((u8 *)animInfo)[1];
    table = *(u32 *)table;
    direction = direction * 4 + table - 4;
    direction = *(u16 *)((u8 *)direction + 2);
    if (direction > 0x0C) goto end;
    if (direction < minDirection) goto end;
    if ((*((u16 *) ((u8 *)sprite + 2))) & 0x10)
        vx = 0x20000;
    else
        vx = 0xFFFE0000;
    *((u32 *) ((u8 *)motion + 0x10)) = vx;
    goto done;
end:
    *((u32 *) ((u8 *)motion + 0x10)) = 0;
done:
    advanceMotion(motion, 0);
    return ((u8 *)animInfo)[0] & 2;
}
