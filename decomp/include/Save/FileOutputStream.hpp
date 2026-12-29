#pragma once

#include "Library/FileIo.hpp"
#include "Types.hpp"

class CrossMgr;
class FileSelectShadowLinkList;
struct S_001020C4;
struct S_0025C464_0;
struct S_003C7BAC;
struct S_003C7BAC_0;
struct S_003C95F8;
struct S_003C95F8_0;
struct S_003C98E4;
struct S_003C9950;
struct S_003C9950_;
class SaveMgr;
class ShadowLinkList;
class SleepMgr;
namespace nn { namespace fs { class FileOutputStream; } }
namespace sead { class Heap; }

// 0x18 bytes, as far as is known
class nn::fs::FileOutputStream
{
public:
    s32 tryInitialize(const char* path, bool createsIfMissing); // 003C7D28

    s32 unk0; // 0
    nn::fs::FileBase mFileBase; // 4
};

// 0x48 bytes, as far as is known
struct S_0025C464_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

// 0x34 bytes, as far as is known
struct S_003C7BAC_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x8 bytes, as far as is known
struct S_003C9950
{
    S_003C9950* unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_003C95F8_0
{
    s32 unk0; // 0
    S_001020C4* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_003C95F8
{
    S_003C95F8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C98E4
{
    S_001020C4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9950_
{
    S_001020C4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C7BAC
{
    S_003C7BAC_0* unk0; // 0
};

// The list that the file select uses; it only takes care of the StreetPass box and the messages of deleted files.
// 0x518 bytes, as far as is known
class FileSelectShadowLinkList
{
public:
    virtual void vf00(s32 a1); // v00
    void deletePacket(s32 fileId); // 001520C4
    void removeBox(); // 00152218
    static ShadowLinkList* createInstance(sead::Heap* heap); // 0029FAB4

    u8 unk4[0x510];
    CrossMgr* mCrossMgr; // 514
};

namespace nn { namespace fs { s32 mountSaveData(const char* archiveName); } } // 003C7BAC
namespace nn { namespace fs { s32 commitSaveData(const char* archiveName); } } // 003C7C28
namespace nn { namespace fs { s32 formatSaveData(s32 fileNumMax, s32 directoryNumMax, bool isDuplicateAll); } } // 003C7C84
namespace nn { namespace fs { s32 openArchive(void** outArchive, s32 archiveId); } } // 003C95F8
namespace nn { namespace fs { s32 cmdControlArchive(s32* session, s32 a1, s32 archiveLow, s32 archiveHigh, s32 action, void* input, s32 inputSize, void* output, s32 outputSize); } } // 003C98E4
namespace nn { namespace fs { s32 cmdFormatSaveData(s32* session, s32 archiveId, s32 pathType, void* path, s32 pathSize, s32 blockNum, s32 directoryNumMax, s32 fileNumMax, s32 directoryBucketNum, s32 fileBucketNum, bool isDuplicateAll); } } // 003C9950
namespace nn { namespace fs { s32 getBucketNum(s32 num); } } // 003E30DC
namespace nn { namespace fs { void* findArchive(const char* path); } } // 006760E0

extern SaveMgr* sSaveMgr;
extern const char* sSaveArchiveName;
extern SleepMgr* sSleepMgr;
extern void* sSaveArchive;
extern s32 sFsSession;
