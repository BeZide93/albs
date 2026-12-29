void _printf_fp_infnan(PrintfState* state, s32 conversion, s32 kind, s32 sign)
{
    const s32 notANumber = 7;
    const char* text;
    if (kind >= notANumber) {
        text = state->mFlags & cPrintfFlag_UpperCase ? "NAN" : "nan";
    } else {
        text = state->mFlags & cPrintfFlag_UpperCase ? "INF" : "inf";
    }
    state->mFlags &= ~cPrintfFlag_Zero;
    state->mWidth -= 3;
    if (sign != '\0') --state->mWidth;
    _printf_pre_padding(state);
    if (sign != '\0') {
        state->put(sign);
        ++state->mCount;
    }
    state->mCount += 3;
    for (s32 i = 0; i < 3; ++i) state->put(text[i]);
    _printf_post_padding(state);
}
