#include "Library/StringPrintOutput.hpp"

#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void sead::StringPrintOutput::print(const char* string, s32 length)
{
    const char* destination;
    sead::BufferedSafeString* string2 = mString;
    s32 length2 = mLength;
    string2->assureTermination();
    s32 restSize = 0;
    if (length2 < string2->mBufferSize && length2 >= 0) {
        destination = &string2->mStringTop[length2];
        restSize = string2->mBufferSize - length2;
        ((char*)destination)[restSize - 1] = 0;
    } else {
        destination = (const char*)restSize;
    }
    s32 copyLength = length;
    if (length < 0) copyLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(string))->calcLength();
    if (restSize <= copyLength) copyLength = restSize - 1;
    memcpy((void*)destination, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(string))->cstr(), copyLength);
    ((char*)destination)[copyLength] = 0;
    mLength += copyLength;
}
