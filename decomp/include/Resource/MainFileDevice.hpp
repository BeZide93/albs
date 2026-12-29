#pragma once

#include "Resource/FileDevice.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00489CB0_0;
namespace sead { class FileHandle; }
namespace sead { class Heap; }
namespace sead { class MainFileDevice; }

// 0x24 bytes, as far as is known
struct S_00489CB0_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// Nintendo's sead::MainFileDevice, mounted as "main": it passes every call on to the device of the console.
// 0x54 bytes
class sead::MainFileDevice : public sead::FileDevice
{
public:
    MainFileDevice(sead::Heap* heap); // 0010D78C
    ~MainFileDevice(); // 0049048C
    virtual bool doIsMatchDevice(sead::FileHandle* handle); // 0057E9E4 v20
    virtual bool doIsAvailable(); // 0057D21C v24
    virtual sead::FileDevice* doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 00490408 v2C
    virtual bool doClose(sead::FileHandle* handle); // 00490438 v30
    virtual bool doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size); // 00490420 v34
    virtual bool doGetFileSize(u32* outSize, sead::FileHandle* handle); // 00490400 v48
    virtual bool doIsExistFile(bool* outIsExisting, const sead::SafeString& path); // 00489CD8 v4C
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44

    sead::FileDevice* mFileDevice; // 50
};
