u32 mbrlen(const char* text, u32 size, s32* state)
{
    return mbrtowc(NULL, text, size, state);
}
