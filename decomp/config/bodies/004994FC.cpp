s32 sead::WBufferedSafeString::format(const char16* format, ...)
{
    const char16* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    va_list args;
    va_start(args, format);
    s32 length = vswprintf(stringTop, bufferSize, format, args);
    va_end(args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char16*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}
