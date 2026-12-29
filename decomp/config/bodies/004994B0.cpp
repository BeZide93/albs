s32 sead::BufferedSafeString::format(const char* format, ...)
{
    const char* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    va_list args;
    va_start(args, format);
    s32 length = vsnprintf(stringTop, bufferSize, format, args);
    va_end(args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}
