#pragma once

#include "Types.hpp"

namespace nngx { class ProgramState; }
namespace nngx { class ShaderBinary; }

// The shader programs, and what the reserved fragment uniforms put in the registers of the graphics chip. A mask says which bytes of a register have to be written again.
// 0x1774 bytes, as far as is known
class nngx::ProgramState
{
public:
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x7fc];
    s32 unk808; // 808
    u8 unk80C[0x7fc];
    nngx::ShaderBinary* mShaderBinaries; // 1008
    s32 mSavedRegisters[189]; // 100C
    s32 mRegisters[189]; // 1300
    u8 mSavedRegisterMasks[189]; // 15F4
    u8 mRegisterMasks[189]; // 16B1
    u8 unk176E[0x6];
};
