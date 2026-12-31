#pragma once

#include "Types.hpp"

struct S_003E6AA8;
struct S_003FD888;
struct S_003FD944__4;
struct S_003FDE18_4;
struct S_003FF0D8;
class SarcFileInfo;
class SarcFileName;
class SarcFileNode;
class SarcReader;
namespace nw { namespace ut { class BinaryBlockHeader; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// The start of each block of a layout, animation or texture file. What follows the size belongs to the image block of a texture, the only one that is looked for this way.
// 0x10 bytes, as far as is known
class nw::ut::BinaryBlockHeader
{
public:
    u32 mKind; // 0
    u32 mSize; // 4
    u16 mWidth; // 8
    u16 mHeight; // A
    u8 unkC[0x2];
    u8 mFormat; // E
    u8 mTextureFlags; // F
};

// 0x8 bytes, as far as is known
struct S_003FD888
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Finds files in a SARC archive that lies in memory.
// 0x1c bytes, as far as is known
class SarcReader
{
public:
    SarcReader(); // 003FDD44
    ~SarcReader(); // 003FDD6C
    bool attach(void* data); // 003FD9B4
    s32 readFileNames(s32* index, SarcFileName* names, s32 num); // 003FDC34
    s32 findFile(const char* path); // 003FDB08
    void* getFile(s32 index, SarcFileInfo* outInfo); // 003FD944

    void* mData; // 0
    void* mFileTable; // 4
    const char* mNames; // 8
    s32 mNodeNum; // C
    SarcFileNode* mNodes; // 10
    s32 mFileData; // 14
    bool mIsNativeEndian; // 18
    u8 unk19[0x3];
};

// 0xc bytes, as far as is known
struct S_003FD944__4
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class SarcFileNode
{
public:
    u32 mHash; // 0
    s32 mNameOffset; // 4
    s32 mStart; // 8
    s32 mEnd; // C
};

// 0x8 bytes, as far as is known
class SarcFileInfo
{
public:
    s32 mOffset; // 0
    s32 mSize; // 4
};

// 0x4 bytes, as far as is known
struct S_003FF0D8
{
    S_003E6AA8* unk0; // 0
};

// 0x20 bytes, as far as is known
class nw::ut::BinaryFileHeader
{
public:
    u32 mSignature; // 0
    u16 mByteOrder; // 4
    u16 mHeaderSize; // 6
    s32 mVersion; // 8
    s32 mFileSize; // C
    u16 mBlockCount; // 10
    u8 unk12[0x2];
    u16 unk14; // 14
    u8 unk16[0x2];
    s32 unk18; // 18
    u8 unk1C[0x4];
};

// 0x8c bytes, as far as is known
struct S_003FDE18_4
{
    S_003FDE18_4* unk0; // 0
    u8 unk4[0x84];
    s32 unk88; // 88
};

namespace nw { namespace ut { bool isValidBinaryFile(nw::ut::BinaryFileHeader* header, u32 signature, u32 version, s32 minBlockNum); } } // 003E6600
namespace nw { namespace ut { nw::ut::BinaryBlockHeader* getNextBinaryBlock(nw::ut::BinaryFileHeader* header, nw::ut::BinaryBlockHeader* block); } } // 003E6680
