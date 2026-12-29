#pragma once

#include "Types.hpp"

class CtpkFile;
class DefaultShaderMgr;
struct S_002C0E38_0;
struct S_006019B8;
namespace nw { namespace lyt { class Drawer; } }

// The head of the package; a CtpkTexture for each texture follows it.
// 0x20 bytes, as far as is known
class CtpkFile
{
public:
    s32 unk0; // 0
    u8 unk4[0x2];
    u16 mTextureNum; // 6
    s32 mDataOffset; // 8
    u8 unkC[0x4];
    s32 mHashTableOffset; // 10
    u8 unk14[0xc];
};

// 0xc bytes, as far as is known
struct S_006019B8
{
    const char* unk0; // 0
    s32 unk4; // 4
    CtpkFile* unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_002C0E38_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

s32 findCtpkTexture(CtpkFile* file, const char* path); // 0011E55C
void endCommandPart(nw::lyt::Drawer* drawer, u32* commands); // 0041E918
u32 calcCrc32(const char* data, s32 size); // 005FEE34
s32 findCtpkHash(void* table, s32 num, s32 entrySize, u32 hash, void* args); // 006019B8

extern DefaultShaderMgr* sDefaultShaderMgr;
