#pragma once

#include "Net/ShadowLinkPacket.hpp"
#include "Resource/sead__ArchiveRes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class ArchiveFileInfo; }
namespace sead { class Heap; }
namespace sead { class SharcArchiveHeader; }
namespace sead { class SharcArchiveRes; }
namespace sead { class SharcFatEntry; }
namespace sead { class SharcFatHeader; }

// 0x50 bytes, as far as is known
class sead::SharcArchiveHeader
{
public:
    char mSignature[4]; // 0
    u16 mHeaderSize; // 4
    u16 mByteOrder; // 6
    u32 mFileSize; // 8
    u32 mDataBlockOffset; // C
    u16 mVersion; // 10
    u8 unk12[0x2];
    ShadowLinkPacket unk14; // 14
};

// 0x8 bytes, as far as is known
class sead::ArchiveFileInfo
{
public:
    u32 mStartOffset; // 0
    u32 mLength; // 4
};

// 0xc bytes, as far as is known
class sead::SharcFatHeader
{
public:
    char mSignature[4]; // 0
    u16 mHeaderSize; // 4
    u16 mFileNum; // 6
    u32 mHashKey; // 8
};

// 0x10 bytes, as far as is known
class sead::SharcFatEntry
{
public:
    u32 mHash; // 0
    u32 mNameOffset; // 4
    u32 mDataStartOffset; // 8
    u32 mDataEndOffset; // C
};

// Nintendo's sead::SharcArchiveRes: an archive of the kind SARC, whose files are found by the hash of their names.
// 0x44 bytes, as far as is known
class sead::SharcArchiveRes : public sead::ArchiveRes
{
public:
    SEAD_RTTI_OVERRIDE(sead::SharcArchiveRes, sead::ArchiveRes);
    SharcArchiveRes(); // 004937B0
    ~SharcArchiveRes(); // 0048FBB0
    virtual s32 getLoadDataAlignment(); // 0057D20C v14
    virtual void doCreate(u8* buffer, u32 size, sead::Heap* heap); // 00489A6C v18
    virtual u8* getFileImpl(const sead::SafeString& path, sead::ArchiveFileInfo* outInfo); // 004933C4 v1C
    virtual u8* getFileFastImpl(s32 entryId, sead::ArchiveFileInfo* outInfo); // 00493584 v20
    virtual s32 convertPathToEntryIdImpl(const sead::SafeString& path); // 004935EC v24
    virtual s32 sf28() { return 0; } // never called: not in the game, v28
    virtual s32 sf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 sf30() { return 0; } // never called: not in the game, v30
    virtual s32 sf34() { return 0; } // never called: not in the game, v34
    virtual bool prepareArchive(void* archive); // 00493408 v38

    bool mIsEnabled; // 24
    u8 unk25[0x3];
    sead::SharcArchiveHeader* mArchiveHeader; // 28
    sead::SharcFatHeader* mFatHeader; // 2C
    u8* mFntBlock; // 30
    s32 mFatEntryNum; // 34
    sead::SharcFatEntry* mFatEntries; // 38
    u8* mDataBlock; // 3C
    u8 mEndian; // 40
    u8 unk41[0x3];
};
