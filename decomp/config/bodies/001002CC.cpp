s32 _printf_charcount(PrintfState* state, s32 conversion, va_list args)
{
    void* count = va_arg(args, void*);
    if (state->mFlags & cPrintfFlag_Char) {
        *(s8*)count = state->mCount;
    } else if (state->mFlags & cPrintfFlag_Short) {
        *(s16*)count = state->mCount;
    } else if (state->mFlags & cPrintfFlag_LongLong) {
        *(s64*)count = state->mCount;
    } else {
        *(s32*)count = state->mCount;
    }
    return 1;
}
