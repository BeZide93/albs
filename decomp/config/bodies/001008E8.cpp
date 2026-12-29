s32 wcsncmp(const char16* left, const char16* right, u32 size)
{
    for (; size != 0; --size, ++left, ++right) {
        if (*left == L'\0' || *left != *right) return *left - *right;
    }
    return 0;
}
