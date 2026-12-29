#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0067626C;
struct S_0067626C_;
struct S_0067627C;
struct S_0067627C_;
struct S_0067629C;
struct S_00676328;

// 0x4 bytes, as far as is known
struct S_0067626C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067626C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067627C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067627C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067629C
{
    S_00676328* unk0; // 0
};

namespace nn { namespace fs { void* findArchive(const char16* path); } } // 006761A0
namespace nn { namespace os { void copyThreadParam(s32* param, s32* copy); } } // 0067626C
namespace nn { namespace os { void copyThreadParamPointer(void** param, void** copy); } } // 0067627C
namespace nn { namespace os { void callThreadFunction(s32 function, s32* param); } } // 0067628C
namespace nn { namespace os { void destroyThreadParam(void* param); } } // 00676298
