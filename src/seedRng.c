extern vu32 D_0200A260; /* PRNG state, advanced by nextRandomWord */
#define gRngState D_0200A260

/* Seed the game's pseudo-random number generator. */
void seedRng(s32 seed) {
    gRngState = (u32)seed;
}
