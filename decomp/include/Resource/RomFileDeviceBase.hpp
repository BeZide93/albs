#pragma once

#include "Resource/FileDevice.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FileHandle; }
namespace sead { class RomFileDeviceBase; }

// Reads the files of the game's ROM archive with the console's file system; mLastResult is what the last call answered.
// 0x58 bytes
class sead::RomFileDeviceBase : public sead::FileDevice
{
public:
    RomFileDeviceBase(const sead::SafeString& driveName); // 0010CAE0
    ~RomFileDeviceBase(); // 00499E7C
    virtual bool doIsAvailable(); // 0057FA9C v24
    virtual sead::FileDevice* doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 00499C60 v2C
    virtual bool doClose(sead::FileHandle* handle); // 00499DF8 v30
    virtual bool doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size); // 00499D80 v34
    virtual bool doGetFileSize(u32* outSize, sead::FileHandle* handle); // 0049991C v48
    virtual bool doIsExistFile(bool* outIsExisting, const sead::SafeString& path); // 00499974 v4C
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44

    s32 mLastResult; // 50
    u8 unk54; // 54
    u8 unk55[0x3];
};
