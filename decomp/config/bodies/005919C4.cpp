extern const u32 data_006C3A04[];

f32 reduceAngleF(s32* outQuadrant, s32 bits, f32 angle)
{
    if ((u32)(bits << 1) >= 0xFF000000) {                                    // infinity or not a number
        *outQuadrant = -1;
        return angle;
    }
    // The table holds the binary digits of 2 / pi: three words of them, from where the angle's exponent says.
    u32 mantissa = 0x80000000 | bits << 8;
    s32 exponent = (((u32)bits << 1) >> 24) - 0x78;
    s32 shift = exponent & 31;
    const u32* digits = &data_006C3A04[exponent >> 5];
    u32 first = digits[0] << shift | (shift ? digits[1] >> (32 - shift) : 0);
    u32 second = digits[1] << shift | (shift ? digits[2] >> (32 - shift) : 0);
    u32 third = digits[2] << shift | (shift ? digits[3] >> (32 - shift) : 0);
    u64 low = (u64)second * mantissa + ((u64)third * mantissa >> 32);
    u64 high = (u64)first * mantissa + (low >> 32);
    u32 quadrant = ((u32)(high >> 32) + 0x20) >> 6;
    *outQuadrant = quadrant;
    f32 upper = (f32)(s32)((u32)(high >> 32) << 26 | (u32)high >> 19 << 13);
    f32 middle = (f32)((u32)high << 13) * 1.9073486e-6f;
    f32 rest = (f32)(u32)low * 3.637979e-12f;
    f32 rounded = flt((u32)(::bits(upper + middle + rest) + 0x800) >> 12 << 12);
    rest = rest - (rounded - upper - middle);
    f32 result = rounded * 1.12649703e-13f + rest * 3.6572953e-10f + rounded * 3.6561687e-10f;
    if (bits < 0) {
        *outQuadrant = 0x10000000 - quadrant;
        return -result;
    }
    return result;
}
