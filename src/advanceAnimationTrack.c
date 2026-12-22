struct A1 { u8 f0; u8 f1; u16 f2; s32 f4; };
struct A0 { u8 pad[0x28]; u16 f28; };
struct AF { u16 duration; u16 frame; };

/**
 * Advances one animation track by a frame: if the track is not paused it bumps its frame counter and,
 * once that passes the current keyframe's duration, moves to the next keyframe and publishes its frame
 * to the object. A duration with bit 0x8000 set marks the end, so it either stops the track or loops
 * back to the first keyframe when the loop flag is set.
 */
void advanceAnimationTrack(struct A0 *object, struct A1 *track, struct AF *keyframes)
{
    struct AF *keyframe;
    u8 flags;
    flags = track->f0 & 2;
    if (flags != 0)
        return;
    if (++track->f4 <= track->f2)
        return;
    keyframe = &keyframes[track->f1];
    
    if (((keyframe->duration) & 0x8000) == 0)
    {
        track->f2 = (keyframe->duration);
        track->f4 = 1;
        track->f1++;
        object->f28 = keyframe->frame;
        return;
    }
    if (track->f0 & 1)
    {
        track->f1 = 0;
        if (((keyframes[0].duration) & 0x8000) == 0)
        {
            track->f2 = (keyframes[0].duration);
            track->f4 = 1;
            track->f1 = 1;
            object->f28 = keyframes[0].frame;
        }
    }
    else
    {
        track->f0 |= 2;
    }
}
