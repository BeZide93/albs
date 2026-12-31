s32 sead::BufferedSafeString::appendWithFormat(const char* format, ...)
{
    const char* stringTop = mStringTop;
    const char* string = cstr();
    s32 length = 0;
    while (string[length] != 0) {
        length++;
        if (length > 0x40000) {
            length = 0;
            break;
        }
    }
    const char* destination = &stringTop[length];
    s32 restSize = mBufferSize - length;
    va_list args;
    va_start(args, format);
    s32 writtenLength = vsnprintf(destination, restSize, format, args);
    va_end(args);
    if (writtenLength < 0 || writtenLength >= restSize) {
        writtenLength = restSize - 1;
        ((char*)destination)[restSize - 1] = 0;
    }
    return writtenLength + length;
}
