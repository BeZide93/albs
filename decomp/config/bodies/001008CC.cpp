extern char16* wcsncpy(char16* to, const char16* from, u32 size) __asm__("func_001008CC");

char16* wcsncpy(char16* to, const char16* from, u32 size)
{
    for (char16* out = to; size-- != 0; ++out) {
        *out = *from;
        if (*from != L'\0') ++from;                                          // the rest is filled with zeros
    }
    return to;
}
