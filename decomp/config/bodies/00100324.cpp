void _sputc(s32 character, char** out)
{
    char* to = *out;
    *to = character;
    *out = to + 1;
}
