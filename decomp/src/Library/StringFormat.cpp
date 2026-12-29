#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"
#include <stdarg.h>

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
    s32 writtenLength = vsnprintf((char*)destination, restSize, format, args);
    va_end(args);
    if (writtenLength < 0 || writtenLength >= restSize) {
        writtenLength = restSize - 1;
        ((char*)destination)[restSize - 1] = 0;
    }
    return writtenLength + length;
}

s32 sead::BufferedSafeString::format(const char* format, ...)
{
    const char* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    va_list args;
    va_start(args, format);
    s32 length = vsnprintf((char*)stringTop, bufferSize, format, args);
    va_end(args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}

s32 sead::WBufferedSafeString::format(const char16* format, ...)
{
    const char16* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    va_list args;
    va_start(args, format);
    s32 length = vswprintf((char16*)stringTop, bufferSize, format, args);
    va_end(args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char16*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}
