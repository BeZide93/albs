#include "Library/ServerDirectory.hpp"

#include "Library/OsConfigDsp.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

extern s32 data_0079CE78;

void nn::fs::ServerDirectory::destroy()
{
    s32 directoryHandle;
    s32 handle = mHandle;
    if (handle != 0) {
        directoryHandle = handle;
        nn::fs::cmdCloseDirectory(&directoryHandle);
    }
    close();
    ((nn::os::CriticalSection*)&data_0079CE7C)->enter();
    field<s32>(this, 0x0) = (s32)data_0079CE70;
    data_0079CE70 = this;
    data_0079CE78--;
    ((nn::os::CriticalSection*)&data_0079CE7C)->leave();
}

void nn::fs::ServerDirectory::close()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

s32 nn::fs::cmdCloseDirectory(s32* directory)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8020000;
    s32 result = ::svc<0x32, 0x1>(v2, *directory);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
