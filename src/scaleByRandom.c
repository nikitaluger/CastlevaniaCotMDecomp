extern u32 nextRandomWord(void);
extern u64 __muldi3(u64, u64);

/* Scale `factor` by the next pseudo-random 32-bit value: return the high 32
 * bits of the 64-bit product (a fixed-point multiply by a random fraction). */
u32 scaleByRandom(u32 factor)
{
    return __muldi3((u64)nextRandomWord(), (u64)factor) >> 32;
}
