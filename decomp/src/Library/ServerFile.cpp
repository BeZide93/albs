#include "Library/ServerFileParts.hpp"

#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServerFile.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

extern s32 data_0079CE3C;

s32 nn::fs::ServerFile::openLinkFile(s32* outFile)
{
    s32 handle;
    handle = getHandle();
    return nn::fs::cmdOpenLinkFile(&handle, outFile);
}

s32 nn::fs::ServerFile::setPriority(s32 priority)
{
    s32 handle;
    handle = getHandle();
    return nn::fs::cmdSetFilePriority(&handle, priority);
}

void nn::fs::ServerFile::destroy()
{
    s32 handle;
    if (mHandle != 0) {
        handle = getHandle();
        nn::fs::cmdCloseFile(&handle);
    }
    close();
    ((nn::os::CriticalSection*)&data_0079CE40)->enter();
    field<s32>(this, 0x0) = (s32)data_0079CE34;
    data_0079CE34 = this;
    data_0079CE3C--;
    ((nn::os::CriticalSection*)&data_0079CE40)->leave();
}

s32 nn::fs::ServerFile::read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 handle[2];
    field<s32>(handle, 0x0) = getHandle();
    return nn::fs::cmdReadFile((s32*)handle, outSize, positionLow, positionHigh, buffer, size);
}

// Writes nothing, with the flag that lets the server write everything out.
s32 nn::fs::ServerFile::flush(s32 a1)
{
    s32 handle;
    s32 writtenSize[1];
    s32 v = ((1 | a1 & ~0xFF) & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | 0x10000 & 0xFF0000;
    s32 flags = v & 0xFFFFFF | ((u32)v >> 0x18 & ~1) << 0x18;
    handle = getHandle();
    return nn::fs::cmdWriteFile(&handle, (s32*)writtenSize, 0, 0, writtenSize, 0, flags & 0xFFFFFF | ((u32)flags >> 0x18 & ~0xFE) << 0x18);
}

s32 nn::fs::ServerFile::write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed)
{
    s32 handle[2];
    s32 v = (((s32)outSize & ~0xFF | isFlushed) & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | isFlushed << 16 & 0xFF0000;
    s32 flags = v & 0xFFFFFF | ((u32)v >> 0x18 & ~1) << 0x18;
    field<s32>(handle, 0x0) = getHandle();
    return nn::fs::cmdWriteFile((s32*)handle, outSize, positionLow, positionHigh, buffer, size, flags & 0xFFFFFF | ((u32)flags >> 0x18 & ~0xFE) << 0x18);
}

void nn::fs::ServerFile::close()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

s32 nn::fs::cmdSetFilePriority(s32* file, s32 priority)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80A0040;
    field<s32>(tls(), 0x84) = priority;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::cmdOpenLinkFile(s32* file, s32* outFile)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80C0000;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        *outFile = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::cmdReadFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80200C2;
    field<s32>(tls(), 0x84) = positionLow;
    field<s32>(tls(), 0x88) = positionHigh;
    field<s32>(tls(), 0x8C) = size;
    field<s32>(tls(), 0x94) = (s32)buffer;
    field<s32>(tls(), 0x90) = 0xC | size << 4;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::cmdCloseFile(s32* file)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8080000;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::cmdWriteFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, s32 flags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8030102;
    field<s32>(tls(), 0x8C) = size;
    field<s32>(tls(), 0x84) = positionLow;
    field<s32>(tls(), 0x88) = positionHigh;
    field<s32>(tls(), 0x90) = flags;
    field<s32>(tls(), 0x94) = 0xA | size << 4;
    field<s32>(tls(), 0x98) = (s32)buffer;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::cmdGetFileSize(s32* file, s32* outSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8040000;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(outSize, (void*)(tls() + 0x88));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ServerFile::getSize(s32* outSize)
{
    s32 handle;
    handle = getHandle();
    return nn::fs::cmdGetFileSize(&handle, outSize);
}

s32 nn::fs::ServerFile::getHandle()
{
    if (mHandle == 0) nn::err::throwFatalErr((s32)(s32)0xE0A046DA, 0x561370);
    return mHandle;
}
