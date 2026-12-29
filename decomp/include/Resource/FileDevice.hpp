#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FileDevice; }
namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }

// 0x50 bytes, as far as is known
class sead::FileDevice : public sead::IDisposer
{
public:
    ~FileDevice(); // 0048A134
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual bool doIsMatchDevice(sead::FileHandle* handle); // 0057D244 v20
    virtual bool doIsAvailable() { return false; } // pure in the game, v24
    virtual u8* doLoad(sead::FileLoadArg* arg); // 00489D04 v28
    virtual sead::FileDevice* doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag) { return NULL; } // pure in the game, v2C
    virtual bool doClose(sead::FileHandle* handle) { return false; } // pure in the game, v30
    virtual bool doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size) { return false; } // pure in the game, v34
    virtual s32 vf38() { return 0; } // pure in the game, v38
    virtual s32 vf3C() { return 0; } // pure in the game, v3C
    virtual s32 vf40() { return 0; } // pure in the game, v40
    virtual s32 vf44() { return 0; } // pure in the game, v44
    virtual bool doGetFileSize(u32* outSize, sead::FileHandle* handle) { return false; } // pure in the game, v48
    virtual bool doIsExistFile(bool* outIsExisting, const sead::SafeString& path) { return false; } // pure in the game, v4C
    bool tryRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size); // 00489F74
    u8* tryLoad(sead::FileLoadArg* arg); // 00489F08
    sead::FileDevice* tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, u32 divSize); // 00489F28
    bool tryClose(sead::FileHandle* handle); // 0048A08C
    bool tryGetFileSize(u32* outSize, sead::FileHandle* handle); // 00489CB0
    bool tryIsExistFile(bool* outIsExisting, const sead::SafeString& path); // 00489CE0
    bool isAvailable(); // 0057D224

    sead::ListNode mListNode; // 10
    sead::FileDevice* mSelf; // 18
    sead::ListImpl* mList; // 1C
    sead::FixedSafeString<32> mDriveName; // 20
    bool mIsPermitted; // 4C
    u8 unk4D[0x3];
};
