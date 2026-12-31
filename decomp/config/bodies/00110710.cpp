extern u64 divide(u32 dividend, u32 divisor) __asm__("func_00110710");

// The compiler calls it for a quotient and a remainder at once: the quotient is the low word, the remainder the high one.
u64 divide(u32 dividend, u32 divisor)
{
    if (divisor == 0) return (u64)dividend << 32 | (u32)__aeabi_idiv0(0);
    u32 quotient = 0;
    for (s32 bit = 31; bit >= 0; --bit) {
        if (dividend >> bit >= divisor) {
            dividend -= divisor << bit;
            quotient |= 1 << bit;
        }
    }
    return (u64)dividend << 32 | quotient;
}
