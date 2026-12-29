#pragma once

#include "Types.hpp"

struct S_003C9BA0;
struct S_C_006EFB40_0;
namespace nn { namespace fs { class ServerDirectory; } }

// 0x14 bytes, as far as is known
struct S_C_006EFB40_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_003C9BA0
{
    s32 unk0; // 0
};

// A directory that the system's file server has opened.
// 0x8 bytes, as far as is known
class nn::fs::ServerDirectory
{
public:
    virtual s32 read(s32* outNum, void* entries, s32 num) { return 0; } // never called: not in the game, v00
    virtual void destroy(); // 003C9338 v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void close(); // 003C93A0 v10

    s32 mHandle; // 4
};

namespace nn { namespace fs { s32 cmdCloseDirectory(s32* directory); } } // 003C9BA0
