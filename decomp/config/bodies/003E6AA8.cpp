void nw::ut::snprintf(const char* buffer, u32 size, u32 maxLength, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (size > maxLength + 1) size = maxLength + 1;
    vsnprintf(buffer, size, format, args);
    va_end(args);
}
