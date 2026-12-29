s32 convertU64ToFloat(s32 low, s32 high)
{
    s32 exponent = 0x4E800000;
    s32 used = 32;
    if (high == 0) {
        high = low;
        used = 0;
        if (high == 0) return low;
    }
    s32 zeros = clz(high);
    used -= zeros;
    u32 top = high << zeros;
    if (used >= 0) top |= lsr(low, used);
    u32 rest = used >= 0 ? lsl(low, 32 - used) : 0;
    s32 result = exponent + (used << 23) + (top >> 8);
    u32 below = top << 25 | (rest != 0);                                    // what is cut off: the nearest one, the even one of two
    if (top >> 7 & 1) {
        result++;
        if (below == 0) result &= ~1;
    }
    return result;
}
