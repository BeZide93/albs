#include "Library/WideBufferedSafeString.hpp"

#include "Library/BufferedSafeString.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// A length of -1: the whole text. Returns how many characters were copied.
s32 copyText(sead::WBufferedSafeString* out, const sead::WSafeString& text, s32 length)
{
    s32 num = length;
    const char16* buffer = out->mStringTop;
    if (length < 0) num = text.calcLength();
    s32 bufferSize = out->mBufferSize;
    if (bufferSize <= num) num = bufferSize - 1;
    memcpy((void*)buffer, (void*)text.cstr(), num << 1);
    ((char16*)buffer)[num] = 0;
    return num;
}
