#pragma once

#include "Library/FsPathType.hpp"
#include "Library/UnitHeap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_003C8238;
struct S_003C8238_0;
struct S_003C854C;
struct S_003C854C_0;
struct S_003C854C_0_0;
struct S_003D25C8_8;
struct S_003D2704;
struct S_003D2704_;
struct S_0068F1B8_;
struct S_0068F324_;
struct S_0068F324__;
struct S_0068F3E4__;
struct S_0068F55C;
namespace nn { namespace fs { class Path; } }
namespace nn { namespace fs { class RomFsArchive; } }
namespace nn { namespace fs { class RomFsArchiveBase; } }
namespace nn { namespace fs { class RomFsDirectory; } }
namespace nn { namespace fs { class RomFsDirectoryInfo; } }
namespace nn { namespace fs { class RomFsEntryKey; } }
namespace nn { namespace fs { class RomFsEntryName; } }
namespace nn { namespace fs { class RomFsFile; } }
namespace nn { namespace fs { class RomFsFileInfo; } }
namespace nn { namespace fs { class RomFsPathParser; } }
namespace nn { namespace fs { class RomFsSubStorage; } }
namespace nn { namespace fs { class RomFsTable; } }
namespace nn { namespace fs { class RomFsTables; } }
namespace nn { namespace fs { class ServerFile; } }

// 0x18 bytes, as far as is known
struct S_003C8238_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_003C8238
{
    S_003C8238_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003C854C_0
{
    S_003C854C_0_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_003C854C
{
    S_003C854C_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003C854C_0_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// A path inside an archive, as the system wants it: its kind, its bytes and how many there are.
// 0xc bytes, as far as is known
class nn::fs::Path
{
public:
    FsPathType mType; // 0
    void* mData; // 4
    s32 mSize; // 8
};

// Takes a path apart, one directory after the other.
// 0x10 bytes, as far as is known
class nn::fs::RomFsPathParser
{
public:
    s32 initialize(const char16* path); // 003D25C8
    s32 getNextDirectoryName(nn::fs::RomFsEntryName* out); // 003D2634
    void clear(); // 003D26EC
    s32 getAsFileName(nn::fs::RomFsEntryName* out); // 005642E4
    bool isDirectoryPath(); // 00564314
    s32 getAsDirectoryName(nn::fs::RomFsEntryName* out); // 00564368

    const char16* mNameStart; // 0
    const char16* mNameEnd; // 4
    const char16* mNext; // 8
    bool mIsFinished; // C
    u8 unkD[0x3];
};

// 0x4 bytes, as far as is known
struct S_003D25C8_8
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// One name out of a path; it isn't ended by a zero.
// 0x8 bytes, as far as is known
class nn::fs::RomFsEntryName
{
public:
    s32 mLength; // 0
    const char16* mName; // 4
};

// 0x4 bytes, as far as is known
struct S_0068F1B8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0068F324__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0068F324_
{
    s32 unk0; // 0
};

// Entries that are found by the hash of their name and their parent directory.
// 0x28 bytes, as far as is known
class nn::fs::RomFsTable
{
public:
    s32 findDirectoryEntry(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key, u32 hash, const char16* name, s32 nameSize); // 0068F1B8
    s32 getDirectoryEntry(s32* outParent, nn::fs::RomFsDirectoryInfo* outInfo, void* nameBuffer, s32* outNameSize, s32 position); // 0068F324
    s32 findFileEntry(s32* outPosition, nn::fs::RomFsFileInfo* outInfo, nn::fs::RomFsEntryKey* key, u32 hash, const char16* name, s32 nameSize); // 0068F3E4

    s32 mBucketOffset[2]; // 0
    u32 mBucketNum; // 8
    nn::fs::RomFsSubStorage* mBucketStorage; // C
    s32 mEntryOffset[2]; // 10
    s32 mEntrySize; // 18
    nn::fs::RomFsSubStorage* mEntryStorage; // 1C
    u8 unk20[0x8];
};

// 0x4 bytes, as far as is known
struct S_0068F3E4__
{
    s32 unk0; // 0
};

// What an entry is looked up by: the directory it is in and its name.
// 0xc bytes, as far as is known
class nn::fs::RomFsEntryKey
{
public:
    s32 mParent; // 0
    nn::fs::RomFsEntryName mName; // 4
};

// 0x4 bytes, as far as is known
struct S_0068F55C
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_003D2704
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// Where the next file beside this one is, and where this one's bytes are.
// 0x14 bytes, as far as is known
class nn::fs::RomFsFileInfo
{
public:
    s32 mNext; // 0
    s32 mOffset[2]; // 4
    s32 mSize[2]; // C
};

// 0x30 bytes, as far as is known
struct S_003D2704_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x8];
    nn::fs::RomFsFileInfo unk14; // 14
    u8 unk28[0x8];
};

// One part of the image: in memory if it was cached, otherwise read from the archive.
// 0x10 bytes, as far as is known
class nn::fs::RomFsSubStorage
{
public:
    s32 read(s32 a1, s32 positionLow, s32 positionHigh, void* buffer, s32 size); // 003C8184

    u8* mMemory; // 0
    s32 mSize; // 4
    nn::fs::RomFsArchive* mArchive; // 8
    s32 mOffset; // C
};

// The tables at the start of a RomFS image: one of all directories and one of all files, each with its hash buckets.
// 0x50 bytes, as far as is known
class nn::fs::RomFsTables
{
public:
    s32 getParentDirectory(s32* outPosition, nn::fs::RomFsEntryKey* outKey, nn::fs::RomFsDirectoryInfo* outInfo, s32 parent, s32 nameLength, const char16* name, const char16* path); // 0068F55C
    s32 findPath(nn::fs::RomFsEntryKey* outParentKey, nn::fs::RomFsDirectoryInfo* outParentInfo, nn::fs::RomFsEntryKey* outKey, s32 isDirectory, const char16* path); // 0068F5E8
    s32 getDirectory(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key); // 0068F9A8

    nn::fs::RomFsTable mDirectories; // 0
    nn::fs::RomFsTable mFiles; // 28
};

// Where the next directory beside this one is, and the first directory and the first file inside it.
// 0xc bytes, as far as is known
class nn::fs::RomFsDirectoryInfo
{
public:
    s32 mNext; // 0
    s32 mFirstDirectory; // 4
    s32 mFirstFile; // 8
};

// What a RomFS image can do as an archive; its files can only be read.
// 0x130 bytes, as far as is known
class nn::fs::RomFsArchiveBase
{
public:
    virtual s32 openFile(nn::fs::RomFsFile** outFile, nn::fs::Path* path, s32 openMode); // 003C854C v00
    virtual s32 openDirectory(nn::fs::RomFsDirectory** outDirectory, nn::fs::Path* path); // 003C8238 v04
    virtual s32 deleteFile(nn::fs::Path* path); // 003C8178 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh); // 003C816C v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void destroy() = 0; // v30
    virtual ~RomFsArchiveBase() {} // v34
    virtual s32 createStorage(nn::fs::ServerFile** out, s32 file) = 0; // v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 openLinkFile(s32* outFile); // 003C8300 v44

    s32 mPriority; // 4
    nn::fs::ServerFile* mStorage; // 8
    nn::fs::ServerFile* mStoragesByPriority[5]; // C
    nn::fs::RomFsTables mTables; // 20
    nn::fs::RomFsSubStorage mDirectoryBuckets; // 70
    nn::fs::RomFsSubStorage mDirectoryEntries; // 80
    nn::fs::RomFsSubStorage mFileBuckets; // 90
    nn::fs::RomFsSubStorage mFileEntries; // A0
    s32 mBodyOffset; // B0
    u8 unkB4[0x4];
    nn::fnd::UnitHeap mFileHeap; // B8
    nn::fnd::UnitHeap mDirectoryHeap; // F4
};

namespace nn { namespace fs { s32 getParentDirectoryName(nn::fs::RomFsEntryName* out, nn::fs::RomFsEntryName* name, const char16* path); } } // 003D2704
