u32 wcslen(const char16* text)
{
    u32 length = 0;
    while (text[length] != L'\0') ++length;
    return length;
}
