#pragma once

#include "Resource/FileDevice.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }
namespace sead { class Heap; }

// The drive "any": it asks one device after the other and uses the first that has the file.
// 0x60 bytes
class AnyFileDevice : public sead::FileDevice
{
public:
    AnyFileDevice(s32 capacity, sead::Heap* heap, s32 alignment); // 0010949C
    ~AnyFileDevice(); // 0048C678
    virtual bool doIsMatchDevice(sead::FileHandle* handle); // 0057DE24 v20
    virtual bool doIsAvailable(); // 0057DDE0 v24
    virtual u8* doLoad(sead::FileLoadArg* arg); // 0048C5C0 v28
    virtual sead::FileDevice* doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 0048C5EC v2C
    virtual bool doClose(sead::FileHandle* handle); // 0048A07C v30
    virtual bool doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size); // 0048C630 v34
    virtual bool doGetFileSize(u32* outSize, sead::FileHandle* handle); // 00489CA0 v48
    virtual bool doIsExistFile(bool* outIsExisting, const sead::SafeString& path); // 0048C590 v4C
    sead::FileDevice* findDevice(const sead::SafeString& path); // 0057DE78
    bool addDevice(sead::FileDevice* device); // 00109470
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44

    sead::PtrArray<sead::FileDevice> mDevices; // 50
    sead::FileDevice* mCurrentDevice; // 5C
};
