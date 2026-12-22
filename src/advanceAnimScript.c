extern void advanceAnimTrack(void *, void *);

struct WaveDeltas { u32 deltas[8]; };
extern struct WaveDeltas gWaveDeltas;
struct ScriptEntry { u16 a, b; };

/* Advance an animation script; when its value changes, step a fixed-point wave
 * and apply the same delta to two sound accumulators. */
/**
 * Advances an animation track and reads the current script entry's value; when that value changes it
 * applies the next fixed-point wave delta to two sound accumulators and rotates the wave index. Used
 * by enemy script handlers to drive sound modulation from animation data.
 */
void advanceAnimScript(void *ctx, u8 *anim, u8 *soundA, u8 *soundB) {
    struct WaveDeltas waveDeltas;
    u32 *scriptTable;
    s32 scriptIndex;
    u16 entryValue;

    waveDeltas = gWaveDeltas;
    advanceAnimTrack(ctx, anim);
    scriptTable = *(u32 **)(anim + 0x08);
    scriptIndex = *(s16 *)(anim + 0x0E) + *(u8 *)(anim + 0x01);
    entryValue = ((struct ScriptEntry *)((u8 *)*(u32 **)scriptTable + scriptIndex * 4 - 4))->b;
    if (entryValue != *(u16 *)(soundB + 0x3E)) {
        *(u16 *)(soundB + 0x3E) = entryValue;
        *(u32 *)(soundA + 0x0C) += waveDeltas.deltas[*(u8 *)(soundB + 0x3C) & 7];
        *(u32 *)(soundB + 0x38) += waveDeltas.deltas[*(u8 *)(soundB + 0x3C) & 7];
        *(u8 *)(soundB + 0x3C) = (*(u8 *)(soundB + 0x3C) + 1) & 7;
    }
}
