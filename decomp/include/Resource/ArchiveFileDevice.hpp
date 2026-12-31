#pragma once

#include "Resource/FileDevice.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_004942DC;
struct S_0049448C;
struct S_C_006F68D8_50;
struct S_C_006F68D8_50_0;
namespace sead { class ArchiveFileDevice; }
namespace sead { class ArchiveRes; }
namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }

// 0x4 bytes, as far as is known
struct S_004942DC
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_C_006F68D8_50_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_C_006F68D8_50
{
    S_C_006F68D8_50_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0049448C
{
    s32 unk0; // 0
};

// Nintendo's sead::ArchiveFileDevice: the files in an archive as if they were a drive of their own.
// 0x54 bytes, as far as is known
class sead::ArchiveFileDevice : public sead::FileDevice
{
public:
    ~ArchiveFileDevice(); // 00494500
    virtual bool doIsAvailable(); // 0057EF6C v24
    virtual u8* doLoad(sead::FileLoadArg* arg); // 00494374 v28
    virtual sead::FileDevice* doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 004943FC v2C
    virtual bool doClose(sead::FileHandle* handle); // 004944E8 v30
    virtual bool doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size); // 0049448C v34
    virtual bool doGetFileSize(u32* outSize, sead::FileHandle* handle); // 004942DC v48
    virtual bool doIsExistFile(bool* outIsExisting, const sead::SafeString& path); // 00494310 v4C
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44

    sead::ArchiveRes* mArchive; // 50
};
