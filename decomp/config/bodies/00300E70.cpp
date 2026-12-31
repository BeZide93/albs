void _snputwc(s32 character, char16** out)
{
    if (out[0] < out[1]) *out[0]++ = character;                              // where the next one goes, and the end
}
