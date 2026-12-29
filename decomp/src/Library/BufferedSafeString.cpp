#include "Library/BufferedSafeString.hpp"

#include "Library/FallbackFont.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// A length of -1: the whole text. Returns how many characters were copied.
s32 copyText(sead::BufferedSafeString* out, const sead::SafeString& text, s32 length)
{
    s32 num = length;
    const char* buffer = out->mStringTop;
    if (length < 0) num = text.calcLength();
    s32 bufferSize = out->mBufferSize;
    if (bufferSize <= num) num = bufferSize - 1;
    memcpy((void*)buffer, (void*)text.cstr(), num);
    ((char*)buffer)[num] = 0;
    return num;
}

// A length of -1: the whole text. Returns how many characters were copied.
s32 copyText_00689894(sead::BufferedSafeString* out, const sead::SafeString& text, s32 length)
{
    s32 num = length;
    const char* buffer = out->mStringTop;
    if (length < 0) num = text.calcLength();
    s32 bufferSize = out->mBufferSize;
    if (bufferSize <= num) num = bufferSize - 1;
    memcpy((void*)buffer, (void*)text.cstr(), num);
    ((char*)buffer)[num] = 0;
    return num;
}

s32 sead::BufferedSafeString::append(const sead::SafeString& from, s32 length)
{
    char* to = buffer();
    s32 end = calcLength();
    if (length < 0) length = from.calcLength();
    if (length >= mBufferSize - end) length = mBufferSize - end - 1;
    if (length <= 0) return 0;
    memcpy(to + end, from.cstr(), length);
    to[end + length] = '\0';
    return length;
}
