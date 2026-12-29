#pragma once

#include "Types.hpp"

struct S_001020C4;
struct S_003C8F6C;
struct S_003C8F6C_0;
struct S_003C9278;
struct S_003C9278_0;
struct S_003C96B8;
struct S_003C9714;
struct S_003C9764;
struct S_003C97F4;
struct S_003C97F4_;
struct S_003C9880;
struct S_003C9880_;
struct S_003C99A8;
struct S_003C99A8_;
struct S_C_006EFB60_0;
namespace nn { namespace fs { class Path; } }
namespace nn { namespace fs { class ServerArchive; } }
namespace nn { namespace fs { class ServerDirectory; } }
namespace nn { namespace fs { class ServerFile; } }

// 0x8 bytes, as far as is known
struct S_003C97F4
{
    S_003C97F4* unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_003C9764
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x38 bytes, as far as is known
struct S_C_006EFB60_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x8 bytes, as far as is known
struct S_003C8F6C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003C8F6C
{
    S_003C8F6C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003C9278_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003C9278
{
    S_003C9278_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C96B8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9714
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C97F4_
{
    S_001020C4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9880
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9880_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C99A8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C99A8_
{
    s32 unk0; // 0
};

// An archive that the system's file server has opened; everything is asked of it.
// 0x10 bytes, as far as is known
class nn::fs::ServerArchive
{
public:
    virtual s32 openFile(nn::fs::ServerFile** outFile, nn::fs::Path* path, s32 openMode); // 003C9278 v00
    virtual s32 openDirectory(nn::fs::ServerDirectory** outDirectory, nn::fs::Path* path); // 003C8F6C v04
    virtual s32 deleteFile(nn::fs::Path* path); // 003C8EC0 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh); // 003C8E50 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void destroy(); // 003C8F1C v30
    virtual ~ServerArchive(); // 003C93C8 v34
    s32 getSession(); // 0056130C

    s32 mSession; // 4
    s32 mArchive[2]; // 8
};

namespace nn { namespace fs { s32 cmdCreateFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 attributes, s32 sizeLow, s32 sizeHigh); } } // 003C96B8
namespace nn { namespace fs { s32 cmdDeleteFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize); } } // 003C9714
namespace nn { namespace fs { s32 cmdOpenArchive(s32* session, s32* outArchive, s32 archiveId, s32 pathType, void* path, s32 pathSize); } } // 003C9764
namespace nn { namespace fs { s32 cmdCloseArchive(s32* session, s32 a1, s32 archiveLow, s32 archiveHigh); } } // 003C97C4
namespace nn { namespace fs { s32 cmdGetFormatInfo(s32* session, s32* outTotalSize, s32* outDirectoryNumMax, s32* outFileNumMax, bool* outIsDuplicateAll, s32 archiveId, s32 pathType, void* path, s32 pathSize); } } // 003C97F4
namespace nn { namespace fs { s32 cmdOpenDirectory(s32* session, s32* outDirectory, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize); } } // 003C9880
namespace nn { namespace fs { s32 cmdOpenFile(s32* session, s32* outFile, s32 transaction, s32 a3, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 openMode, s32 attributes); } } // 003C99A8
