extern s32 _printf_int_common(PrintfState* state, s32 count, const char* prefix, s32 prefixLength) __asm__("func_003000D0");

// The buffer holds the digits from the last to the first.
s32 _printf_int_common(PrintfState* state, s32 count, const char* prefix, s32 prefixLength)
{
    s32 minimum = 1;
    if (state->mFlags & cPrintfFlag_Precision) {
        minimum = state->mPrecision;
        state->mFlags &= ~cPrintfFlag_Zero;
    }
    s32 zeros = minimum > count ? minimum - count : 0;
    state->mWidth -= zeros + count + prefixLength;

    if ((state->mFlags & cPrintfFlag_Zero) == 0) _printf_pre_padding(state);
    for (s32 i = 0; i < prefixLength; ++i) {
        state->put(prefix[i]);
        ++state->mCount;
    }
    if (state->mFlags & cPrintfFlag_Zero) _printf_pre_padding(state);        // zeros go between the sign and the number
    while (zeros-- > 0) {
        state->put('0');
        ++state->mCount;
    }
    while (count-- > 0) {
        state->put(state->mBuffer[count]);
        ++state->mCount;
    }
    _printf_post_padding(state);
    return state->mFlags & cPrintfFlag_LongLong ? 2 : 1;                     // how many words of the arguments are used up
}
