#include "Resource/Path.hpp"

#include "Library/CompareText.hpp"
#include "Library/FindText.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool sead::Path::getDriveName(sead::BufferedSafeString* out, const sead::SafeString& path)
{
    s32 isFound;
    if (out->mBufferSize > 0) {
        *((char*)out->mStringTop) = 0;
    } else {
        const char* p = out->cstr();
        s32 i = 0;
        while (p[i] != 0) {
            i++;
            if (i > 0x40000) break;
        }
    }
    s32 separator = findText(path, ":");
    if (separator == -1) {
        isFound = 0;
    } else {
        const char* stringTop = out->mStringTop;
        s32 length = separator;
        if (separator < 0) length = path.calcLength();
        s32 bufferSize = out->mBufferSize;
        if (bufferSize <= length) length = bufferSize - 1;
        memcpy((void*)stringTop, (void*)path.cstr(), length);
        isFound = 1;
        ((char*)stringTop)[length] = 0;
    }
    return isFound;
}

void sead::Path::getPathExceptDrive(sead::BufferedSafeString* out, const sead::SafeString& path)
{
    const char* outTop;
    s32 end;
    if (out->mBufferSize > 0) {
        *((char*)out->mStringTop) = 0;
    } else {
        const char* p = out->cstr();
        s32 i = 0;
        while (p[i] != 0) {
            i++;
            if (i > 0x40000) break;
        }
    }
    s32 separator = findText(path, "://");
    if (separator == -1) {
        outTop = out->mStringTop;
        s32 outLength = out->calcLength();
        s32 length = path.calcLength();
        s32 bufferSize = out->mBufferSize;
        if (bufferSize <= length) length = bufferSize - 1;
        if (length <= 0) return;
        memcpy((void*)outTop, (void*)path.cstr(), length);
        end = length;
        if (end <= outLength) return;
    } else {
        const char* stringTop2 = (const char*)path.calcLength();
        const char* p2 = (const char*)(separator + 3);
        s32 v9 = 0;
        if ((s32)p2 >= v9) {
            p2 = stringTop2;
            v9 = separator + 3;
            if ((s32)p2 >= v9) stringTop2 = path.mStringTop;
        }
        const char* rest = (s32)p2 < v9 ? data_00725978 : &stringTop2[separator + 3];
        outTop = out->mStringTop;
        s32 clearedLength = out->calcLength();
        s32 restLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(rest))->calcLength();
        s32 restBufferSize = out->mBufferSize;
        if (restBufferSize <= restLength) restLength = restBufferSize - 1;
        if (restLength <= 0) return;
        memcpy((void*)outTop, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(rest))->cstr(), restLength);
        end = restLength;
        if (end <= clearedLength) return;
    }
    ((char*)outTop)[end] = 0;
}

bool sead::Path::getExt(sead::BufferedSafeString* out, const sead::SafeString& path)
{
    s32 extChar;
    s32 hasSlash;
    if (out->mBufferSize > 0) {
        *((char*)out->mStringTop) = 0;
    } else {
        const char* p = out->cstr();
        s32 i = 0;
        while (p[i] != 0) {
            i++;
            if (i > 0x40000) break;
        }
    }
    s32 dot = rfindText(path, ".");
    if (dot >= 0) {
        const char* stringTop = path.cstr();
        s32 pathLength = sead::SafeString::calcLength(stringTop);
        s32 v4 = dot;
        s32 v5 = 0;
        if (v4 >= v5) {
            v4 = pathLength;
            v5 = dot;
            if (v4 >= v5) stringTop = path.mStringTop;
        }
        const char* ext = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(v4 < v5 ? data_00725978 : &stringTop[dot]))->cstr();
        s32 j = 0;
        for (;;) {
            extChar = (s8)ext[j];
            if (extChar == 0) break;
            if (extChar != 0x2F) {
                j++;
                if (j <= 0x40000) continue;
                break;
            }
            hasSlash = 1;
        L4A:;
            if (hasSlash != 0) return false;
            const char* stringTop2 = (const char*)path.calcLength();
            const char* p3 = (const char*)(dot + 1);
            s32 v7 = 0;
            if ((s32)p3 >= v7) {
                p3 = stringTop2;
                v7 = dot + 1;
                if ((s32)p3 >= v7) stringTop2 = path.mStringTop;
            }
            out->copy((s32)p3 < v7 ? data_00725978 : &stringTop2[dot + 1]);
            return true;
        }
        hasSlash = 0;
        goto L4A;
    }
    return false;
}
