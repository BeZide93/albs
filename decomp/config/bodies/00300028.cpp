void _printf_pre_padding(PrintfState* state)
{
    char padding = state->mFlags & cPrintfFlag_Zero ? '0' : ' ';
    if (state->mFlags & cPrintfFlag_Left) return;
    for (s32 left = state->mWidth; left > 0; --left) {
        state->put(padding);
        ++state->mCount;
    }
}
