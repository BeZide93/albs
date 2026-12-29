void _printf_post_padding(PrintfState* state)
{
    if ((state->mFlags & cPrintfFlag_Left) == 0) return;
    for (s32 left = state->mWidth; left > 0; --left) {
        state->put(' ');
        ++state->mCount;
    }
}
