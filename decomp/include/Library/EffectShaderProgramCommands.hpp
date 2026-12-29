#pragma once

#include "Types.hpp"

struct S_003F6EC0;
struct S_003F6F80__0;
struct S_003F6F84_0;
namespace nw { namespace eft { class Heap; } }
namespace nw { namespace eft { class ResShaderProgram; } }
namespace nw { namespace eft { class ShaderProgram; } }
namespace sead { class Heap; }

// 0x4 bytes, as far as is known
struct S_003F6EC0
{
    sead::Heap* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_003F6F84_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_003F6F80__0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// What the effect library gets its memory from.
// 0x4 bytes, as far as is known
class nw::eft::Heap
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void* alloc(u32 size, s32 alignment) = 0; // v08
    virtual void free(void* memory) = 0; // v0C

};

// 0x10 bytes, as far as is known
class nw::eft::ShaderProgram
{
public:
    ShaderProgram(); // 003F41E0
    u32* writeCommands(u32* commands); // 003F6E84
    void init(u32* commands, nw::eft::ResShaderProgram* resource); // 003F41C8
    void setCommands(u32* commands, nw::eft::ResShaderProgram* resource); // 003F6EC0
    void finalize(nw::eft::Heap* heap); // 003F6F80
    void freeCommands(nw::eft::Heap* heap); // 003F6F84

    s32 unk0; // 0
    u32* mCommands; // 4
    s32 mCommandNum; // 8
    bool mIsCommandsExternal; // C
    u8 unkD[0x3];
};
