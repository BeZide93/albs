#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_003C8AB4;
struct S_003C8AB4_0;
struct S_003C8ACC;
struct S_003C8ACC_0;
struct S_003C8BB8;
struct S_003C8BB8_0;
struct S_003C8BD8;
struct S_003C8BD8_0;
struct S_00489F74;
struct S_0049991C;
struct S_00499D80;
namespace nn { namespace fs { class Directory; } }
namespace nn { namespace fs { class DirectoryBase; } }
namespace nn { namespace fs { class FileStream; } }
namespace sead { class FileDeviceMgr; }

// 0x4 bytes, as far as is known
struct S_003C8AB4
{
    S_003C8AB4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003C8AB4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003C8ACC
{
    S_003C8ACC_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_003C8ACC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class nn::fs::DirectoryBase
{
public:
    s32 tryOpen(const char16* path); // 003C8AF8

    void* mDirectory; // 0
};

// 0x4 bytes, as far as is known
struct S_003C8BB8
{
    S_003C8BB8_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_003C8BB8_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_003C8BD8
{
    S_003C8BD8_0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_003C8BD8_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_00489F74
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0049991C
{
    s32 unk0; // 0
};

// A directory of an archive that is looked through.
// 0x8 bytes, as far as is known
class nn::fs::Directory
{
public:
    u8 unk0[0x4];
    nn::fs::DirectoryBase mDirectoryBase; // 4
};

// 0x4 bytes, as far as is known
struct S_00499D80
{
    s32 unk0; // 0
};

namespace nn { namespace fs { void closeDirectory(void* directory); } } // 003C8AB4
namespace nn { namespace fs { s32 getFileSize(s32* outSize, void* file); } } // 003C8ACC
namespace nn { namespace fs { s32 flushFile(void* file); } } // 003C8BB8
namespace nn { namespace fs { void closeFile(void* file); } } // 003C8BD8
namespace sead { s32 openDirectory(nn::fs::Directory* directory, const sead::SafeString& archiveName, const sead::SafeString& path); } // 00499AF0
namespace sead { s32 openFile(nn::fs::FileStream* file, const sead::SafeString& archiveName, const sead::SafeString& path, s32 openMode); } // 00499B9C

extern sead::FileDeviceMgr* sFileDeviceMgr;
