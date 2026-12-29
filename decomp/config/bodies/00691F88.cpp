s32 _frem(s32 x, s32 y)
{
    const u32 cInfinity = 0xFF000000, cNan = 0x7FC00000, cOne = 0x10000;
    u32 sizeX = x << 1, sizeY = y << 1;
    if (sizeX >= cInfinity || sizeY >= cInfinity) {
        if (sizeX >= cInfinity || sizeY > cInfinity) return cNan;
        return sizeX != 0 && sizeX < 0x1000000 ? 0 : x;                      // what is left of dividing by infinity
    }
    s32 exponentY = (u32)y >> 7 & 0xFF0000, exponentX = (u32)x >> 7 & 0xFF0000;
    if (exponentX == 0 || exponentY == 0) {                                 // a zero, or too small for a normal number
        if (exponentY == 0) return cNan;
        return sizeX == 0 ? x : 0;
    }
    bool isNegative = x < 0, wasNegative = x < 0, wasSubtracted = false;
    u32 rest = 0x80000000 | x << 8, divisor = 0x80000000 | y << 8;
    exponentY -= cOne;
    while (exponentX > exponentY) {
        wasSubtracted = false;
        if (rest >= 0x80000000) {
            wasSubtracted = true;
            if (rest < divisor) {
                rest = divisor - rest;
                isNegative = !isNegative;
            } else {
                rest -= divisor;
            }
        }
        rest <<= 1;
        exponentX -= cOne;
    }
    if (exponentX >> 16 >= exponentY >> 16 && (rest > divisor || (rest == divisor && wasSubtracted))) {
        rest = divisor * 2 - rest;
        isNegative = !isNegative;
    }
    bool isWhole = rest >> 31;
    rest <<= 1;
    if (!isWhole) {
        if (rest == 0) return wasNegative ? 0x80000000 : 0;
        s32 shift = clz(rest) + 1;
        rest = rest << (shift - 1) << 1;
        exponentX -= shift << 16;
    }
    if (exponentX <= 0) return 0;
    return exponentX << 7 | rest >> 9 | isNegative << 31;
}
