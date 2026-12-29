#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0049B1BC;
struct S_0049B1BC_4;
struct S_0049B2D0;
struct S_0049B2D0_;
struct S_0049B570;

// 0x8 bytes, as far as is known
struct S_0049B2D0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0049B570
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0049B1BC
{
    s32 unk0; // 0
    S_0049B1BC_4* unk4; // 4
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_0049B1BC_4
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0xc bytes, as far as is known
struct S_0049B2D0_
{
    s32 unk0; // 0
    u8* unk4; // 4
    s32 unk8; // 8
};

namespace sead { namespace Path { bool getDriveName(sead::BufferedSafeString* out, const sead::SafeString& path); } } // 0049B1BC
namespace sead { namespace Path { void getPathExceptDrive(sead::BufferedSafeString* out, const sead::SafeString& path); } } // 0049B2D0
namespace sead { namespace Path { bool getExt(sead::BufferedSafeString* out, const sead::SafeString& path); } } // 0049B570

extern const char* data_00725978;
