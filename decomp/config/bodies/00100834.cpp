extern char* strncat(char* to, const char* from, u32 size) __asm__("func_00100834");

char* strncat(char* to, const char* from, u32 size)
{
    char* end = to;
    while (*end != '\0') ++end;
    while (size-- != 0) {
        if ((*end++ = *from++) == '\0') return to;
    }
    *end = '\0';
    return to;
}
