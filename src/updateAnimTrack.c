void emitSpriteCommand(s32, s32, s32, s32);

/**
 * Steps one keyframe track by one tick: bumps the track's wait timer and,
 * once it expires, moves to the next keyframe and submits that keyframe's
 * command to the sprite command builder. When the keyframe table reaches its
 * end marker the track either loops back to the first keyframe or is flagged
 * as stopped.
 */
void updateAnimTrack(s32 gfx, u8 *track, u16 *keyframes, s32 commands, s32 srcTiles, s32 dstTiles) {
    u32 stopFlag = (u8)(track[0] & 2);
    u16 command;

    if (stopFlag == 0) {
        s32 timer = *(s32 *)(track + 4) + 1;
        *(s32 *)(track + 4) = timer;
        if (timer > (s32)*(u16 *)(track + 2)) {
            u8 *keyframe = (u8 *)keyframes + track[1] * 4;
            if (!(*(u16 *)keyframe & 0x8000)) {
                *(u16 *)(track + 2) = *(u16 *)keyframe;
                *(s32 *)(track + 4) = 1;
                track[1] = track[1] + 1;
                command = *(u16 *)(keyframe + 2);
            } else {
                if (!(track[0] & 1)) {
                    goto flagstore;
                }
                track[1] = stopFlag;
                {
                    if (keyframes[0] & 0x8000) {
                        return;
                    }
                    *(u16 *)(track + 2) = keyframes[0];
                }
                *(s32 *)(track + 4) = 1;
                track[1] = 1;
                command = keyframes[1];
            }
            emitSpriteCommand(gfx, (command << 3) + commands, srcTiles, dstTiles);
        }
    }
    return;

flagstore:
    track[0] |= 2;
    return;
}
