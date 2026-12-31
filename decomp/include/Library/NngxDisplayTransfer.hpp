#pragma once

#include "Types.hpp"

struct S_00601AF0_20;
namespace nngx { class Cmdlist; }

// 0x4 bytes, as far as is known
struct S_00601AF0_20
{
    u8 unk0[0x4];
};

s32 sqrtBits(s32 value); // 00601AA0
namespace nngx { void addDisplayTransferRequest(nngx::Cmdlist* cmdlist, s32 source, s32 sourceWidth, s32 sourceHeight, s32 sourceFormat, s32 destination, s32 width, s32 height, s32 format, s32 antiAliasMode, s32 isFlipped, s32 blockSize); } // 00601AF0
