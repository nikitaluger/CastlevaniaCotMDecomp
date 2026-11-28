extern void copyBytes(void *a, void *b, u32 c);
extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern void spawnType211Effect(s32, s32, s32, s32, s32, s32);
extern s32 signedRemainder(s16, s32);
extern void sub_080C31E0(void *, s32);
extern u8 gJitteredParticleOffsetsB[];

static inline u8 andBF(u8 b)
{
    u32 m = 0xBF;
    m &= b;
    return (u8)m;
}

/* Each frame, spawn two type-0x211 particles at table-driven positions jittered
 * randomly around the owner; when the countdown expires, call its stored handler. */
void updateJitteredParticleEmitterB(void *entity)
{
    u32 offsets[16];
    s32 *yOffsets;
    s32 tableOffset;
    s32 offsetIndex;
    s32 xOffset;
    s32 yPos;
    s32 xPos;
    s32 spawnParam;
    s32 jitter;
    s32 wrappedIndex;
    s32 particleIndex;
    s32 duration;
    s16 framesLeft;
    s16 initialFramesLeft;
    void *sprite;
    void *motion;
    void *animTrack;

    sprite = *(void **)((u8 *)entity + 0x38);
    motion = *(void **)((u8 *)entity + 0x3C);
    animTrack = (u8 *)motion + 0x48;
    xPos = *(s16 *)((u8 *)animTrack + 0x14);
    initialFramesLeft = xPos;
    if (initialFramesLeft <= 2) {
        *(u8 *)(*(u8 **)((u8 *)animTrack + 4) + 1) = 0;
        *(u8 *)((u8 *)sprite + 0x2A) = andBF(*(u8 *)((u8 *)sprite + 0x2A));
    }
    copyBytes(offsets, (void *)gJitteredParticleOffsetsB, 0x40);
    particleIndex = 0;
    yOffsets = (s32 *)((u8 *)offsets + 4);
    do {
        offsetIndex = (*(s16 *)((u8 *)animTrack + 0x14) * 2) + particleIndex;
        wrappedIndex = offsetIndex;
        if (offsetIndex < 0) {
            wrappedIndex = offsetIndex + 7;
        }
        tableOffset = (offsetIndex - ((wrappedIndex >> 3) * 8)) * 8;
        xOffset = *(s32 *)((u8 *)offsets + tableOffset);
        spawnParam = *(s32 *)((u32)yOffsets + tableOffset);
        jitter = randomSignedOffset(0x40000);
        xPos = *(s32 *)((u8 *)motion + 8);
        xPos += jitter;
        xOffset = (xOffset << 0x13) + 0xFFF40000;
        xPos += xOffset;
        jitter = randomSignedOffset(0x40000);
        yPos = *(s32 *)((u8 *)motion + 0xC);
        yPos += jitter;
        spawnParam = (spawnParam << 0x13) + 0xFFFC0000;
        yPos += spawnParam;
        spawnParam = scaleByRandom(0x2000);
        jitter = 0x800;
        spawnParam += jitter;
        framesLeft = *(s16 *)((u8 *)animTrack + 0x14);
        duration = signedRemainder(framesLeft, 3);
        spawnType211Effect(xPos, yPos, 0, spawnParam, 0x4000, (s16)duration);
        particleIndex++;
    } while (particleIndex <= 1);
    jitter = (u16) *(s16 *)((u8 *)animTrack + 0x14) - 1;
    *(s16 *)((u8 *)animTrack + 0x14) = (s16)jitter;
    if ((s32)(jitter << 0x10) <= 0) {
        sub_080C31E0(entity, *(s32 *)((u8 *)entity + 0x24));
    }
}
