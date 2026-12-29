// The engine's strings: a pointer that knows how to end its string, and buffers of a fixed size. Those with a W hold 16-bit characters.
#pragma once

#include <stdarg.h>

#include "Types.hpp"

extern "C" void* memcpy(void* to, const void* from, size_t size);
extern "C" void* memmove(void* to, const void* from, size_t size); // where the two areas overlap

namespace sead {

class SafeString
{
public:
    enum { cMaximumLength = 0x40000 };

    SafeString() : mStringTop("") {}
    SafeString(const char* string) : mStringTop(string) {}
    virtual ~SafeString() {}

    const char* cstr() const
    {
        assureTermination();
        return mStringTop;
    }

    s32 calcLength() const { return calcLength(cstr()); }

    static s32 calcLength(const char* string)
    {
        s32 length = 0;
        while (string[length] != '\0') {
            if (++length > cMaximumLength) break;
        }
        return length > cMaximumLength ? 0 : length;
    }

    bool isEqual(const SafeString& other) const
    {
        assureTermination();
        const char* top = cstr();
        if (top == other.cstr()) return true;
        for (s32 i = 0; i <= cMaximumLength; i++) {
            if (mStringTop[i] != other.mStringTop[i]) return false;
            if (mStringTop[i] == '\0') return true;
        }
        return false;
    }

    virtual void assureTermination() const;

    const char* mStringTop; // 4
};

class BufferedSafeString : public SafeString
{
public:
    BufferedSafeString(char* buffer, s32 size) : SafeString(buffer), mBufferSize(size)
    {
        if (size <= 0) {
            mStringTop = NULL;
            mBufferSize = 0;
        } else {
            buffer[size - 1] = '\0';
        }
    }

    char* buffer() const { return const_cast<char*>(mStringTop); }
    s32 bufferSize() const { return mBufferSize; }

    void copy(const SafeString& from)
    {
        char* to = buffer();
        s32 length = from.calcLength();
        if (length >= mBufferSize) length = mBufferSize - 1;
        memcpy(to, from.cstr(), length);
        to[length] = '\0';
    }

    // Behind what is there already.
    void append(const SafeString& from)
    {
        char* to = buffer();
        s32 end = calcLength();
        s32 at = end < 0 ? 0 : end;
        s32 length = from.calcLength();
        if (length >= mBufferSize - at) length = mBufferSize - at - 1;
        if (length <= 0) return;
        memcpy(to + at, from.cstr(), length);
        if (at + length > end) to[at + length] = '\0';
    }

    s32 append(const SafeString& from, s32 length);
    s32 format(const char* format, ...);
    s32 formatV(const char* format, va_list args);
    s32 appendWithFormat(const char* format, ...);

    virtual void assureTermination() const;

    s32 mBufferSize; // 8
};

template <s32 N>
class FixedSafeStringBase : public BufferedSafeString
{
public:
    FixedSafeStringBase() : BufferedSafeString(mBuffer, N) { mBuffer[0] = '\0'; }

    char mBuffer[N]; // C
};

template <s32 N>
class FixedSafeString : public BufferedSafeString
{
public:
    FixedSafeString() : BufferedSafeString(mBuffer, N) { mBuffer[0] = '\0'; }
    FixedSafeString(const SafeString& from) : BufferedSafeString(mBuffer, N) { copy(from); }

    FixedSafeString& operator=(const SafeString& from)
    {
        copy(from);
        return *this;
    }

    char mBuffer[N]; // C
};

// One that begins with a text made by printf's rules.
template <s32 N>
class FormatFixedSafeString : public FixedSafeStringBase<N>
{
public:
    FormatFixedSafeString() {}
    FormatFixedSafeString(const char* format, ...)
    {
        va_list args;
        va_start(args, format);
        this->formatV(format, args);
        va_end(args);
    }
};

class WSafeString
{
public:
    enum { cMaximumLength = 0x40000 };

    WSafeString() {}
    WSafeString(const char16* string) : mStringTop(string) {}
    virtual ~WSafeString() {}

    const char16* cstr() const
    {
        assureTermination();
        return mStringTop;
    }

    s32 calcLength() const { return calcLength(cstr()); }

    static s32 calcLength(const char16* string)
    {
        s32 length = 0;
        while (string[length] != 0) {
            if (++length > cMaximumLength) break;
        }
        return length > cMaximumLength ? 0 : length;
    }

    virtual void assureTermination() const;

    const char16* mStringTop; // 4
};

class WBufferedSafeString : public WSafeString
{
public:
    WBufferedSafeString(char16* buffer, s32 size) : WSafeString(buffer), mBufferSize(size) { buffer[size - 1] = 0; }

    s32 format(const char16* format, ...);
    s32 formatV(const char16* format, va_list args);

    virtual void assureTermination() const;

    s32 mBufferSize; // 8
};

} // namespace sead

s32 copyText(sead::WBufferedSafeString* out, const sead::WSafeString& text, s32 length);

namespace sead {

template <s32 N>
class WFixedSafeStringBase : public WBufferedSafeString
{
public:
    WFixedSafeStringBase() : WBufferedSafeString(mBuffer, N) { mBuffer[0] = 0; }

    char16 mBuffer[N]; // C
};

template <s32 N>
class WFixedSafeString : public WBufferedSafeString
{
public:
    WFixedSafeString() : WBufferedSafeString(mBuffer, N) { mBuffer[0] = 0; }
    WFixedSafeString(const WSafeString& from) : WBufferedSafeString(mBuffer, N) { copyText(this, from, -1); }

    char16 mBuffer[N]; // C
};

template <s32 N>
class WFormatFixedSafeString : public WFixedSafeStringBase<N>
{
public:
    WFormatFixedSafeString() {}
    WFormatFixedSafeString(const char16* format, ...)
    {
        va_list args;
        va_start(args, format);
        this->formatV(format, args);
        va_end(args);
    }
};

} // namespace sead
